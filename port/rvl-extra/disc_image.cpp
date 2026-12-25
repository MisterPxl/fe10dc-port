/* disc_image.cpp: reads the game straight from the player's disc image (fe10/disc_image.h,
 * docs/port/DISC_IMAGE.md).
 *
 * The library (nod, https://github.com/encounter/nod, MIT or Apache-2.0) is loaded with dlopen /
 * LoadLibrary: libnod.so, libnod.dylib or nod.dll next to the program or in the package's library
 * folder. FE10_NOD names another file.
 *
 * All reads of the game go through one host thread. Game threads run on stacks of the size the
 * Wii game gave them, which is too little for a decompressor, and the preemption signal is for
 * game code only.
 */
#include "fe10/disc_image.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <algorithm>
#include <condition_variable>
#include <filesystem>
#include <list>
#include <memory>
#include <mutex>
#include <thread>
#include <unordered_map>

#include "fe10/sha1.h"
#include "nod/nod.h"

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#else
#include <dlfcn.h>
#include <limits.h>
#include <pthread.h>
#include <signal.h>
#include <unistd.h>
#ifdef __APPLE__
#include <mach-o/dyld.h>
#endif
#endif

std::string fe10_dvd_host_name(const std::string& sjis);   /* dvd_rvl.cpp */

namespace {
namespace fs = std::filesystem;
const char kGameId[] = "RFEE01";
const char* const kDolSha1[] = {"1accc9a2d2dfaa00ba7aed41b53823876e328eb0",    /* US Rev 0 main.dol */
                                "d1b8deabfec5a96bf38945665ffe203867612c1c"};   /* US Rev 1 main.dol */
#ifndef FE10_BUILD_DOL_SHA1   /* the main.dol the native tables were generated from (CMakeLists.txt) */
#define FE10_BUILD_DOL_SHA1 ""
#endif
constexpr size_t kOpenFiles = 8;   /* files kept open: music and movies are read piece by piece */

struct Lib {
    decltype(&nod_error_message) error_message = nullptr;
    decltype(&nod_disc_open) disc_open = nullptr;
    decltype(&nod_disc_open_partition_kind) disc_open_partition_kind = nullptr;
    decltype(&nod_disc_header) disc_header = nullptr;
    decltype(&nod_partition_open_file) partition_open_file = nullptr;
    decltype(&nod_partition_meta) partition_meta = nullptr;
    decltype(&nod_read) read = nullptr;
    decltype(&nod_seek) seek = nullptr;
    decltype(&nod_free) free = nullptr;
    const char* name = "nod";
    bool ok = false;
};

#ifndef FE10_IOS
fs::path programDir() {
#if defined(_WIN32)
    wchar_t w[4096];
    DWORD n = GetModuleFileNameW(nullptr, w, 4096);
    return n && n < 4096 ? fs::path(std::wstring(w, n)).parent_path() : fs::path(".");
#elif defined(__APPLE__)
    char p[PATH_MAX];
    uint32_t n = sizeof p;
    return _NSGetExecutablePath(p, &n) == 0 ? fs::path(p).parent_path() : fs::path(".");
#else
    std::error_code ec;
    fs::path p = fs::read_symlink("/proc/self/exe", ec);
    return ec ? fs::path(".") : p.parent_path();
#endif
}
Lib loadLib() {
    Lib l;
#if defined(_WIN32)
    const char* const name = "nod.dll";
#elif defined(__APPLE__)
    const char* const name = "libnod.dylib";
#else
    const char* const name = "libnod.so";
#endif
    l.name = name;
    const fs::path d = programDir();
    std::vector<fs::path> files = {d / name, d / ".." / "lib" / name, d / ".." / "Frameworks" / name,
                                   d / ".." / "tools" / "nod" / name};   /* a checkout: build/port-gfx, build/tools/nod */
    if (const char* e = getenv("FE10_NOD"); e && *e) files = {fs::path(e)};
    for (const fs::path& f : files) {
        std::error_code ec;
        if (!fs::is_regular_file(f, ec)) continue;
#ifdef _WIN32
        HMODULE h = LoadLibraryW(fs::absolute(f, ec).c_str());
        auto sym = [&](const char* s) { return (void*)GetProcAddress(h, s); };
        if (!h) {
            fprintf(stderr, "fe10: disc image: %s cannot be loaded (error %lu)\n", f.string().c_str(), GetLastError());
            continue;
        }
#else
        void* h = dlopen(f.c_str(), RTLD_NOW | RTLD_LOCAL);
        auto sym = [&](const char* s) { return dlsym(h, s); };
        if (!h) {
            fprintf(stderr, "fe10: disc image: %s\n", dlerror());
            continue;
        }
#endif
        l.ok = true;
        auto get = [&](auto& p, const char* s) {
            p = (std::remove_reference_t<decltype(p)>)sym(s);
            if (!p) l.ok = false;
        };
        get(l.error_message, "nod_error_message");
        get(l.disc_open, "nod_disc_open");
        get(l.disc_open_partition_kind, "nod_disc_open_partition_kind");
        get(l.disc_header, "nod_disc_header");
        get(l.partition_open_file, "nod_partition_open_file");
        get(l.partition_meta, "nod_partition_meta");
        get(l.read, "nod_read");
        get(l.seek, "nod_seek");
        get(l.free, "nod_free");
        if (l.ok) return l;
        fprintf(stderr, "fe10: disc image: %s is not a usable nod library\n", f.string().c_str());
    }
    return l;
}
#else
Lib loadLib() { return Lib(); }
#endif
const Lib& lib() {
    static const Lib l = loadLib();
    return l;
}

/* an open image; used by one thread at a time */
class Image {
public:
    Image() = default;
    Image(const Image&) = delete;
    Image& operator=(const Image&) = delete;
    ~Image() { close(); }

    std::string open(const std::string& path) {
        close();
        if (!lib().ok) return "The part of the game that reads disc images (" + std::string(lib().name) + ") could not be loaded. "
                   "Download the game again and keep all its files together, or choose an extracted disc folder.";
        NodDiscOptions o{};
        if (lib().disc_open(path.c_str(), &o, &disc) != NOD_RESULT_OK || !disc) {
            const char* m = lib().error_message();
            fprintf(stderr, "fe10: disc image: %s: %s\n", path.c_str(), m ? m : "not readable");
            disc = nullptr;
            return "This file could not be read as a Wii disc image.";
        }
        NodDiscHeader h{};
        if (lib().disc_header(disc, &h) != NOD_RESULT_OK) return "This file could not be read as a Wii disc image.";
        id.assign(h.game_id, strnlen(h.game_id, 6));
        revision = h.disc_version;
        return "";
    }
    /* the game's partition: decrypts, so only after the game ID was looked at */
    std::string openGame() {
        if (lib().disc_open_partition_kind(disc, NOD_PARTITION_KIND_DATA, nullptr, &part) != NOD_RESULT_OK || !part) {
            const char* m = lib().error_message();
            fprintf(stderr, "fe10: disc image: game partition: %s\n", m ? m : "not readable");
            part = nullptr;
            return "The game data of this disc image could not be read. The file may be damaged.";
        }
        NodPartitionMeta m{};
        if (lib().partition_meta(part, &m) != NOD_RESULT_OK || !m.raw_dol.data || !m.raw_fst.data || !m.raw_boot.data)
            return "The game data of this disc image could not be read. The file may be damaged.";
        boot.assign(m.raw_boot.data, m.raw_boot.data + m.raw_boot.size);
        fst.assign(m.raw_fst.data, m.raw_fst.data + m.raw_fst.size);
        dol.assign(m.raw_dol.data, m.raw_dol.data + m.raw_dol.size);
        return "";
    }
    int64_t read(uint32_t entry, void* dst, size_t len, uint64_t off) {
        if (!part) return -1;
        auto it = std::find_if(files.begin(), files.end(), [&](const File& f) { return f.entry == entry; });
        if (it == files.end()) {
            NodHandle* h = nullptr;
            if (lib().partition_open_file(part, entry, &h) != NOD_RESULT_OK || !h) return -1;
            if (files.size() >= kOpenFiles) {
                lib().free(files.back().h);
                files.pop_back();
            }
            files.push_front({entry, h, 0});
        } else {
            files.splice(files.begin(), files, it);
        }
        File& f = files.front();
        size_t got = 0;
        bool ok = f.pos == off || lib().seek(f.h, (int64_t)off, 0) == (int64_t)off;
        while (ok && got < len) {
            const int64_t n = lib().read(f.h, (uint8_t*)dst + got, len - got);
            if (n < 0) ok = false;
            if (n <= 0) break;
            got += (size_t)n;
        }
        if (!ok) {
            const char* m = lib().error_message();
            fprintf(stderr, "fe10: disc image: entry %u +%#llx: %s\n", entry, (unsigned long long)off, m ? m : "read error");
            lib().free(f.h);   /* the next read opens the file again */
            files.pop_front();
            return -1;
        }
        f.pos = off + got;
        return (int64_t)got;
    }
    void close() {
        if (!lib().ok) return;
        for (File& f : files) lib().free(f.h);
        files.clear();
        if (part) lib().free(part);
        if (disc) lib().free(disc);
        part = disc = nullptr;
    }

    std::string id;
    int revision = -1;
    std::vector<uint8_t> boot, fst, dol;

private:
    struct File {
        uint32_t entry;
        NodHandle* h;
        uint64_t pos;
    };
    NodHandle *disc = nullptr, *part = nullptr;
    std::list<File> files;   /* last used first */
};

std::string sha1Hex(const std::vector<uint8_t>& d) {
    fe10_sha1 c;
    fe10_sha1_init(&c);
    fe10_sha1_update(&c, d.data(), d.size());
    uint8_t h[20];
    fe10_sha1_final(&c, h);
    char hex[41];
    for (int i = 0; i < 20; i++) snprintf(hex + 2 * i, 3, "%02x", h[i]);
    return hex;
}
std::string openChecked(Image& im, const std::string& path) {
    if (std::string e = im.open(path); !e.empty()) return e;
    if (im.id != kGameId) {
        std::string what = im.id.compare(0, 3, "RFE") != 0 || im.id.size() < 4
                               ? "not Fire Emblem: Radiant Dawn (game ID " + (im.id.empty() ? "unknown" : im.id) + ")"
                           : im.id[3] == 'P' ? "the European version (" + im.id + ")"
                           : im.id[3] == 'J' ? "the Japanese version (" + im.id + ")"
                                             : "another version (" + im.id + ")";
        return "This disc is " + what + ". Only the US version of Fire Emblem: Radiant Dawn (RFEE01) is supported.";
    }
    if (im.revision != 0 && im.revision != 1)
        return "This is RFEE01 revision " + std::to_string(im.revision) + ". Only the US revisions 0 and 1 are supported.";
    if (std::string e = im.openGame(); !e.empty()) return e;
    const std::string h = sha1Hex(im.dol);
    const int revision = h == kDolSha1[0] ? 0 : h == kDolSha1[1] ? 1 : -1;   /* the header's number can stay 0 on a Rev 1 disc */
    if (revision < 0 || im.revision > revision)
        return "This is RFEE01, but its main.dol is not the one of revision 0 or 1 (SHA-1 " + h +
               "). Only an unchanged copy of the US release is supported.";
    const char* any = getenv("FE10_ALLOW_REVISION_MISMATCH");
    const std::string built = FE10_BUILD_DOL_SHA1;
    if ((built == kDolSha1[0] || built == kDolSha1[1]) && built != h && !(any && !strcmp(any, "1")))
        return "This build was made for RFEE01 revision " + std::to_string(1 - revision) + ". Your disc is revision " +
               std::to_string(revision) + ". Use a revision " + std::to_string(1 - revision) + " disc, or a build made from your disc.";
    return "";
}

/* ---- the game's image and its reader thread ---- */
struct Request {
    uint32_t entry;
    void* dst;
    size_t len;
    uint64_t off;
    int64_t result = -1;
    bool done = false;
};
struct Reader {
    Image image;
    std::string path;
    std::mutex mu;
    std::condition_variable work, done;
    std::list<Request*> queue;

    void run() {
#ifndef _WIN32
        sigset_t s;   /* preemption is for game threads (os_rvl.cpp) */
        sigemptyset(&s);
        sigaddset(&s, SIGUSR1);
        sigaddset(&s, SIGUSR2);
        pthread_sigmask(SIG_BLOCK, &s, nullptr);
#endif
        std::unique_lock<std::mutex> l(mu);
        for (;;) {
            work.wait(l, [&] { return !queue.empty(); });
            Request* r = queue.front();
            queue.pop_front();
            l.unlock();
            int64_t n = image.read(r->entry, r->dst, r->len, r->off);
            if (n < 0) n = reopen() ? image.read(r->entry, r->dst, r->len, r->off) : -1;
            l.lock();
            r->result = n;
            r->done = true;
            done.notify_all();
        }
    }
    /* a drive that went to sleep or was plugged in again: once more from the start */
    bool reopen() {
        fprintf(stderr, "fe10: disc image: opening %s again\n", path.c_str());
        const std::vector<uint8_t> boot = image.boot, fst = image.fst, dol = image.dol;
        std::string e = image.open(path);
        if (e.empty()) e = image.openGame();
        const bool same = e.empty() && image.boot == boot && image.fst == fst && image.dol == dol;
        if (!same) image.close();
        return same;
    }
    int64_t read(uint32_t entry, void* dst, size_t len, uint64_t off) {
        Request r{entry, dst, len, off};
        std::unique_lock<std::mutex> l(mu);
        queue.push_back(&r);
        work.notify_one();
        done.wait(l, [&] { return r.done; });
        return r.result;
    }
};
Reader* gReader;   /* never destroyed: game threads run until the process ends */
std::vector<uint8_t> gBoot, gFst, gDol;   /* the reader thread may open the image again */

uint32_t be32(const uint8_t* p) { return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3]; }
struct DiscFile {
    uint32_t entry, length;
    std::string path;   /* UTF-8 */
};
/* the files of an FST. An image is a stranger's file: nothing outside the table is read, and no
   name leaves the target folder */
bool listFiles(const std::vector<uint8_t>& d, std::vector<DiscFile>& out) {
    if (d.size() < 12) return false;
    const uint32_t count = be32(&d[8]);
    if (!count || count > d.size() / 12) return false;
    const size_t names = (size_t)count * 12;
    struct Dir {
        uint32_t end;
        std::string path;
    };
    std::vector<Dir> dirs = {{count, ""}};
    for (uint32_t i = 1; i < count; i++) {
        const uint8_t* e = &d[(size_t)i * 12];
        while (dirs.size() > 1 && dirs.back().end <= i) dirs.pop_back();
        const size_t at = names + (be32(e) & 0xFFFFFF);
        if (at >= d.size()) return false;
        const char* s = (const char*)&d[at];
        const std::string n = fe10_dvd_host_name(std::string(s, strnlen(s, d.size() - at)));
        if (n.empty() || n == "." || n == ".." || n.find_first_of("/\\:") != std::string::npos) return false;
        if (e[0]) dirs.push_back({be32(e + 8), dirs.back().path + n + "/"});
        else out.push_back({i, be32(e + 8), dirs.back().path + n});
    }
    return true;
}
fs::path utf8Path(const std::string& s) {
#ifdef _WIN32
    return fs::u8path(s);
#else
    return fs::path(s);
#endif
}
FILE* openWrite(const fs::path& p) {
#ifdef _WIN32
    return _wfopen(p.c_str(), L"wb");
#else
    return fopen(p.c_str(), "wb");
#endif
}
}  // namespace


std::string fe10_disc_check(const std::string& image) {
    Image im;
    return openChecked(im, image);
}

std::string fe10_disc_open(const std::string& image) {
    std::error_code ec;
    std::string path = fs::absolute(utf8Path(image), ec).lexically_normal().u8string();   /* the working folder changes later */
    if (ec) path = image;
    if (gReader) return gReader->path == path ? "" : "Another disc image is open already.";
    auto r = std::make_unique<Reader>();
    if (std::string e = openChecked(r->image, image); !e.empty()) return e;
    r->path = path;
    gBoot = r->image.boot, gFst = r->image.fst, gDol = r->image.dol;
    gReader = r.release();
    std::thread([] { gReader->run(); }).detach();
    fprintf(stderr, "fe10: disc image: the game is read from %s\n", gReader->path.c_str());
    return "";
}
bool fe10_disc_active(void) { return gReader != nullptr; }
const std::string& fe10_disc_path(void) {
    static const std::string none;
    return gReader ? gReader->path : none;
}
const std::vector<uint8_t>& fe10_disc_boot(void) { return gBoot; }
const std::vector<uint8_t>& fe10_disc_fst(void) { return gFst; }
const std::vector<uint8_t>& fe10_disc_dol(void) { return gDol; }
int64_t fe10_disc_read(uint32_t entry, void* dst, size_t len, uint64_t off) {
    return gReader ? gReader->read(entry, dst, len, off) : -1;
}
bool fe10_disc_find(const std::string& hostPath, uint32_t* entry, uint32_t* length) {
    if (!gReader || hostPath.size() <= gReader->path.size() || hostPath.compare(0, gReader->path.size(), gReader->path) != 0) return false;
    auto lower = [](std::string s) {   /* as the game's own lookup: ASCII case does not matter */
        for (char& c : s)
            if (c >= 'A' && c <= 'Z') c = (char)(c + 32);
        return s;
    };
    static const std::unordered_map<std::string, DiscFile> files = [&] {
        std::unordered_map<std::string, DiscFile> m;
        std::vector<DiscFile> v;
        if (!listFiles(gFst, v)) fprintf(stderr, "fe10: disc image: the file list is damaged\n");
        for (DiscFile& f : v) m.emplace(lower(f.path), f);
        return m;
    }();
    const auto it = files.find(lower(hostPath.substr(gReader->path.size() + 1)));
    if (it == files.end()) return false;
    *entry = it->second.entry, *length = it->second.length;
    return true;
}

std::string fe10_disc_unpack(const std::string& image, const std::string& dir, const std::vector<std::string>& what,
                             const std::function<void(double, double)>& progress, const std::function<bool()>& cancelled) {
    Image im;
    if (std::string e = openChecked(im, image); !e.empty()) return e;
    std::vector<DiscFile> all, todo;
    if (!listFiles(im.fst, all)) return "The file list of this disc image is damaged.";
    double total = 0, done = 0;
    for (DiscFile& f : all)
        for (const std::string& w : what)
            if (w.empty() || f.path == w || (f.path.size() > w.size() && f.path[w.size()] == '/' && f.path.compare(0, w.size(), w) == 0)) {
                total += f.length;
                todo.push_back(std::move(f));
                break;
            }
    std::error_code ec;
    const fs::path root = utf8Path(dir);
    fs::create_directories(root, ec);
    if (fs::space_info s = fs::space(root, ec); !ec && (double)s.available < total + 64e6) {
        char t[64];
        snprintf(t, sizeof t, "%.1f GB", (total + 64e6) / 1e9);
        return "Not enough free disk space: " + std::string(t) + " are needed in " + dir + ".";
    }
    std::vector<uint8_t> buf(1 << 20);
    fs::path last;
    for (const DiscFile& f : todo) {
        const fs::path p = root / utf8Path(f.path);
        if (p.parent_path() != last) fs::create_directories(last = p.parent_path(), ec);
        FILE* o = openWrite(p);
        bool ok = o != nullptr;
        for (uint64_t at = 0; ok && at < f.length;) {
            if (cancelled && cancelled()) {
                fclose(o);
                return "Stopped.";
            }
            const size_t n = (size_t)std::min<uint64_t>(buf.size(), f.length - at);
            if (im.read(f.entry, buf.data(), n, at) != (int64_t)n) {
                fclose(o);
                return "The disc image could not be read (" + f.path + ").";
            }
            ok = fwrite(buf.data(), 1, n, o) == n;
            at += n;
            done += (double)n;
            if (progress) progress(done, total);
        }
        if (o && fclose(o) != 0) ok = false;
        if (!ok) return "The game files could not be written to " + dir + ".";
    }
    return "";
}
