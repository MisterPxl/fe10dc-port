/* save_test.cpp: standalone check of the save files' host layer (rvl-extra/nand_host.cpp and
 * card_host.cpp) without the game or its data.
 *
 *   clang++ -std=c++20 -O1 -Iport/include port/tools/save_test.cpp port/rvl-extra/nand_host.cpp \
 *       port/rvl-extra/card_host.cpp -o save_test
 *       (add -static on Windows, -framework CoreFoundation on macOS, -lSDL3 on Linux)
 *   save_test WORK                                       WORK: a scratch folder, emptied
 *
 * Part 1 saves four times the way the game does (safe open, write, safe close), reads each one back,
 * deletes and creates. Part 2 imports a made-up Path of Radiance save twice, removes it, imports again.
 * An empty save file counts as missing; one that cannot be read (macOS, Linux: no permission) is busy (-3),
 * never missing, and is not deleted; a read-only one is not written, and saving works again afterwards;
 * no backup folder without the save file is left behind.
 * On Windows another "program" keeps taking the files for 0.5 s at a time meanwhile. */
#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <string>
#include <thread>
#include <vector>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#else
#include <unistd.h>
#endif
namespace fs = std::filesystem;

static std::string gWork;
extern "C" {
const char* fe10_user_dir(void) { return gWork.c_str(); }
void fe10_cloud_init(const char*) {}
void fe10_cloud_saved(const char*) {}
__attribute__((noreturn)) void fe10_exit_now(void) { exit(3); }   /* "Quit" in nand_host.cpp's message */
int32_t NANDCreate(const char*, uint8_t, uint8_t);
int32_t NANDDelete(const char*);
int32_t NANDSafeOpen(const char*, void*, uint8_t, void*, uint32_t);
int32_t NANDSafeClose(void*);
int32_t NANDRead(void*, void*, uint32_t);
int32_t NANDWrite(void*, const void*, uint32_t);
int fe10_nand_backup(const char*, char*, int);
int fe10_por_import(const char*, char*, int);
int fe10_por_remove(void);
}
static int gFail, gPass;
#define CHECK(c) do { if (c) gPass++; else { gFail++; fprintf(stderr, "FAIL line %d: %s\n", __LINE__, #c); } } while (0)

/* the game starts again on NAND_RESULT_BUSY (few tries: after 5 s nand_host.cpp asks the player) */
template <class F> static int32_t busyRetry(F fn) {
    int32_t r = fn();
    for (int i = 0; i < 3 && r == -3; i++) r = fn();
    return r;
}

/* holds path without sharing for 0.5 s, again and again */
struct Holder {
    std::atomic<bool> stop{false};
    std::atomic<int> held{0};
    std::thread t;
    explicit Holder(std::string path) {
#ifdef _WIN32
        t = std::thread([this, path] {
            while (!stop) {
                HANDLE h = CreateFileA(path.c_str(), GENERIC_READ, 0, nullptr, OPEN_EXISTING, 0, nullptr);
                if (h != INVALID_HANDLE_VALUE) {
                    held++;
                    Sleep(500);
                    CloseHandle(h);
                }
                Sleep(h != INVALID_HANDLE_VALUE ? 60 : 1);
            }
        });
        for (int i = 0; i < 1000 && !held; i++) Sleep(1);
#else
        (void)path;
#endif
    }
    ~Holder() {
        stop = true;
        if (t.joinable()) {
            t.join();
            CHECK(held > 0);
        }
    }
};

int main(int argc, char** argv) {
    if (argc < 2) return fprintf(stderr, "usage: save_test WORK\n"), 2;
    std::error_code ec;
    const fs::path work = fs::absolute(argv[1]);
    fs::remove_all(work, ec);
    fs::create_directories(work, ec);
    gWork = work.string();
    const std::string nand = (work / "nand").string();
#ifdef _WIN32
    _putenv_s("FE10_NAND_DIR", nand.c_str());
#else
    setenv("FE10_NAND_DIR", nand.c_str(), 1);
#endif
    const char* name = "/title/00010000/52464545/data/FE10_US.dat";
    alignas(8) uint8_t info[0x8C];
    std::vector<uint8_t> d(0x20000), r(d.size());

    CHECK(NANDCreate(name, 0, 0) == 0);
    CHECK(NANDCreate(name, 0, 0) == -6);
    {
        Holder hold(nand + name);
        for (int k = 1; k <= 4; k++) {
            memset(d.data(), k, d.size());
            CHECK(NANDSafeOpen(name, info, 2, nullptr, 0) == 0);
            CHECK(NANDWrite(info, d.data(), (uint32_t)d.size()) == (int32_t)d.size());
            CHECK(NANDSafeClose(info) == 0);
            CHECK(busyRetry([&] { return NANDSafeOpen(name, info, 1, nullptr, 0); }) == 0);
            CHECK(NANDRead(info, r.data(), (uint32_t)r.size()) == (int32_t)r.size());
            CHECK(NANDSafeClose(info) == 0);
            CHECK(r == d);
        }
        char where[512];
        CHECK(fe10_nand_backup("test", where, sizeof where) == 1 && where[0]);
        CHECK(busyRetry([&] { return NANDDelete(name); }) == 0);
    }
    CHECK(NANDDelete(name) == -12);
    int left = 0;
    for (auto& e : fs::directory_iterator((nand + name).substr(0, (nand + name).rfind('/')), ec)) (void)e, left++;
    CHECK(left == 0);

    CHECK(NANDCreate(name, 0, 0) == 0);
    CHECK(NANDSafeOpen(name, info, 1, nullptr, 0) == -12);   /* empty */
    {   /* a read-only save file is not written, and saving works again once it is writable */
        const std::string file = nand + name;
        const std::string tmp = file + ".safe.fe10tmp";
        auto save = [&](int mark) {
            memset(d.data(), mark, d.size());
            int32_t res = NANDSafeOpen(name, info, 2, nullptr, 0);
            if (res) return res;
            NANDWrite(info, d.data(), (uint32_t)d.size());
            return NANDSafeClose(info);
        };
        auto first = [&] {
            FILE* f = fopen(file.c_str(), "rb");
            int c = f ? fgetc(f) : -1;
            if (f) fclose(f);
            return c;
        };
        const fs::perms w = fs::perms::owner_write | fs::perms::group_write | fs::perms::others_write;
        CHECK(save(5) == 0);
#ifndef _WIN32
        if (geteuid() != 0)   /* root may write everything */
#endif
        {
            fs::permissions(file, w, fs::perm_options::remove, ec);
            CHECK(save(6) != 0);
            CHECK(!fs::exists(tmp, ec));
            CHECK(first() == 5);
            fs::permissions(file, fs::perms::owner_write, fs::perm_options::add, ec);
        }
        CHECK(save(7) == 0);
        CHECK(first() == 7);
        fs::copy_file(file, tmp, ec);   /* as an earlier version left it */
        fs::permissions(tmp, w, fs::perm_options::remove, ec);
        CHECK(save(8) == 0);
        CHECK(first() == 8);
        CHECK(!fs::exists(tmp, ec));
    }
#ifndef _WIN32
    if (geteuid() != 0) {   /* root may read everything */
        const std::string file = nand + name;
        auto backups = [&] {
            int n = 0;
            for (auto& e : fs::directory_iterator(work / "save_backups", ec)) (void)e, n++;
            return n;
        };
        CHECK(NANDSafeOpen(name, info, 2, nullptr, 0) == 0);
        CHECK(NANDWrite(info, d.data(), (uint32_t)d.size()) == (int32_t)d.size());
        CHECK(NANDSafeClose(info) == 0);
        const int before = backups();
        fs::permissions(file, fs::perms::none, ec);
        CHECK(NANDSafeOpen(name, info, 1, nullptr, 0) == -3);
        CHECK(NANDSafeOpen(name, info, 2, nullptr, 0) == -128);
        CHECK(NANDDelete(name) == -3);
        CHECK(fs::file_size(file, ec) == d.size());
        CHECK(backups() == before);
        fs::permissions(file, fs::perms::owner_read | fs::perms::owner_write, ec);
        CHECK(NANDSafeOpen(name, info, 1, nullptr, 0) == 0);
        CHECK(NANDRead(info, r.data(), (uint32_t)r.size()) == (int32_t)r.size());
        CHECK(NANDSafeClose(info) == 0);
        CHECK(r == d);
    }
#endif
    CHECK(NANDDelete(name) == 0);

    std::vector<uint8_t> g(0x40 + 19 * 0x2000);
    memcpy(g.data(), "GFEE01", 6);
    memcpy(g.data() + 8, "FIREEMBLEM8J", 12);
    g[0x39] = 19;
    const std::string src = (work / "in.gci").string(), kept = (work / "por_save/01-GFEE-FIREEMBLEM8J.gci").string();
    char msg[512];
    auto import = [&](uint8_t mark) {
        g[0x1000] = mark;
        FILE* f = fopen(src.c_str(), "wb");
        fwrite(g.data(), 1, g.size(), f);
        fclose(f);
        int res = fe10_por_import(src.c_str(), msg, sizeof msg);
        if (!res) fprintf(stderr, "import: %s\n", msg);
        return res == 2;
    };
    auto mark = [&] {
        FILE* f = fopen(kept.c_str(), "rb");
        if (!f) return -1;
        fseek(f, 0x1000, SEEK_SET);
        int c = fgetc(f);
        fclose(f);
        return c;
    };
    CHECK(import(1));
    CHECK(mark() == 1);
    CHECK(import(2));   /* over the first one */
    CHECK(mark() == 2);
    {
        Holder hold(kept);
        CHECK(import(3));
        CHECK(fe10_por_remove() == 1);
    }
    CHECK(import(4));
    CHECK(mark() == 4);
    CHECK(!fs::exists(kept + ".tmp", ec));
    printf("%d passed, %d failed\n", gPass, gFail);
    return gFail != 0;
}
