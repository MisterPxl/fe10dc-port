/* P4: NAND (Wii flash file system) on a host folder. PORT_PLAN 4.6 "rvl-extra: NAND".

   The game keeps its save data in its title directory (NANDGetHomeDir). Paths map to
   $FE10_NAND_DIR (default ~/Library/Application Support/fe10_host/nand) + the NAND path, so the home directory
   /title/00010000/52464545/data becomes <root>/title/00010000/52464545/data/.
   NANDFileInfo (0x8C bytes, Wii layout, inside game memory) keeps its fd at +0; the fd
   indexes this file's table of host FILE*. Results follow the SDK (NAND_RESULT_*: 0 OK,
   -3 BUSY, -12 NOEXISTS, -6 EXISTS, -8 INVALID, -128 FATAL); reads/writes return the byte count.
   Asynchronous calls complete before they return (the callback runs synchronously; the game's
   save thread waits for its flag afterwards). */
#include "fe10/replacefile.h"

#include <cerrno>
#include <ctime>
#include <filesystem>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <algorithm>
#include <chrono>
#include <cstring>
#include <string>
#include <sys/stat.h>
#include <thread>
#include <unordered_map>
#include <vector>
#ifdef _WIN32
#include <direct.h>
#include <io.h>
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#else
#include <unistd.h>
#endif
#ifdef __linux__
#include <SDL3/SDL_messagebox.h>
#endif
#if defined(__APPLE__) && !defined(FE10_IOS)
#include <CoreFoundation/CoreFoundation.h>
#endif

extern "C" __attribute__((noreturn)) void fe10_exit_now(void);   /* exit_now.cpp */

#include "fe10/cloud.h"
#include "fe10/nand_observer.h"

#include <atomic>

extern "C" const char* fe10_user_dir(void);   /* settings.cpp */

namespace {
enum {
    NAND_OK = 0,
    NAND_BUSY = -3,   /* the game's save jobs start again on it */
    NAND_EXISTS = -6,
    NAND_INVALID = -8,
    NAND_NOEXISTS = -12,
    NAND_FATAL = -128,
};
const char* kHome = "/title/00010000/52464545/data";
std::string gCwd = kHome;
std::vector<FILE*> gFiles;
std::vector<std::string> gPaths;   /* host path per fd (cloud saves: push after a write) */
/* NANDSafeOpen for writing: per fd, the working copy that NANDSafeClose moves over the file ("" for
   a plain open), and whether every write to it went through. */
struct SafeCopy {
    std::string tmp;
    bool ok = true;
};
std::vector<SafeCopy> gSafe;
std::unordered_map<const void*, void*> gUser;
std::atomic<const Fe10NandObserver*> gObserver{nullptr};   /* fe10/nand_observer.h */

void mkdirs(const std::string& path);
/* FE10_NAND_TEMPLATE=DIR (tests): DIR holds save files (FE10_US.dat, banner.bin, i.e. the
   contents of the title's data directory). At start the data directory under FE10_NAND_DIR is
   emptied and these files are copied in, so every run starts from the same save and the
   template itself is never written. Needs an explicit FE10_NAND_DIR: the player's own saves
   in the default folder are never replaced. */
void applyTemplate(const std::string& r) {
    const char* t = getenv("FE10_NAND_TEMPLATE");
    if (!t || !*t) return;
    if (!getenv("FE10_NAND_DIR") || !*getenv("FE10_NAND_DIR")) {
        fprintf(stderr, "fe10: FE10_NAND_TEMPLATE needs FE10_NAND_DIR (a scratch folder); ignored\n");
        return;
    }
    std::string dst = r + kHome;
    mkdirs(dst);
    for (const char* name : {"FE10_US.dat", "banner.bin"}) {
        std::string d = dst + "/" + name;
        remove(d.c_str());
        FILE* in = fopen((std::string(t) + "/" + name).c_str(), "rb");
        if (!in) continue;
        FILE* out = fopen(d.c_str(), "wb");
        char buf[1 << 16];
        size_t n;
        while (out && (n = fread(buf, 1, sizeof buf, in)) > 0) fwrite(buf, 1, n, out);
        if (out) fclose(out);
        fclose(in);
        fprintf(stderr, "fe10: NAND template %s/%s\n", t, name);
    }
}

/* Save backups: the player's save files (every plain file of the title's data folder) are copied
   to <nand folder>/../save_backups/<date-time>-<why>/ when the game starts and, while playing,
   before a save file is opened for writing (at most every 10 minutes). A backup is only made when
   the files differ from the newest one; the newest 60 are kept. Nothing here ever deletes or
   overwrites a save: it only reads them. Test runs with FE10_NAND_TEMPLATE do not back up. */
namespace fs = std::filesystem;
bool sameFile(const fs::path& a, const fs::path& b) {
    std::error_code ec;
    const auto size = fs::file_size(a, ec);
    if (ec || fs::file_size(b, ec) != size || ec) return false;
    FILE* x = fe10::openFile(a.string(), "rb");
    FILE* y = x ? fe10::openFile(b.string(), "rb") : nullptr;
    bool same = x && y;
    char bx[1 << 14], by[1 << 14];
    while (same) {
        size_t n = fread(bx, 1, sizeof bx, x), m = fread(by, 1, sizeof by, y);
        same = n == m && memcmp(bx, by, n) == 0 && !ferror(x) && !ferror(y);
        if (n < sizeof bx) break;
    }
    if (x) fclose(x);
    if (y) fclose(y);
    return same;
}
fs::path backupDir(const std::string& nandRoot) {
    auto path = fs::path(nandRoot).lexically_normal();
    if (!path.has_filename()) path = path.parent_path();
    return path.parent_path() / "save_backups";
}
/* returns the backup folder (or the newest one when the files are identical to it); "" when there
   was nothing to back up. force: also in test runs (save import, savetransfer.cpp); *ok = false
   when a file could not be copied. */
std::string backupSaves(const std::string& nandRoot, const char* why, bool force = false,
                        bool* ok = nullptr, bool recovery = false) {
    if (ok) *ok = true;
    if (!force && (getenv("FE10_NAND_TEMPLATE") || getenv("FE10_NO_SAVE_BACKUP"))) return {};
    std::error_code ec;
    fs::path data = fs::path(nandRoot + kHome);
    const auto dataStatus = fs::symlink_status(data, ec);
    if (ec == std::errc::no_such_file_or_directory) return {};
    if (ec || !fs::is_directory(dataStatus)) {
        if (ok) *ok = false;
        return {};
    }
    std::vector<fs::path> files;
    for (fs::directory_iterator it(data, ec), end; it != end && !ec; it.increment(ec)) {
        if (fs::is_regular_file(it->symlink_status(ec)) &&
            it->path().filename().string().find(".fe10tmp") == std::string::npos)
            files.push_back(it->path());
        if (ec) break;
    }
    if (ec) {
        if (ok) *ok = false;
        return {};
    }
    if (files.empty()) return {};
    fs::path base = backupDir(nandRoot);
    fs::create_directories(base, ec);
    if (ec || !fs::is_directory(fs::symlink_status(base, ec))) {
        if (ok) *ok = false;
        return {};
    }
    std::vector<fs::path> dirs;
    for (fs::directory_iterator it(base, ec), end; it != end && !ec; it.increment(ec)) {
        if (fs::is_directory(it->symlink_status(ec))) dirs.push_back(it->path());
        if (ec) break;
    }
    if (ec) {
        if (ok) *ok = false;
        return {};
    }
    std::sort(dirs.begin(), dirs.end());
    if (!recovery && !dirs.empty()) {   /* identical to the newest backup: nothing to do */
        bool same = true;
        for (auto& f : files)
            if (!fs::is_regular_file(fs::symlink_status(dirs.back() / f.filename(), ec)) ||
                !sameFile(f, dirs.back() / f.filename())) same = false;
        if (same) return dirs.back().string();
    }
    char ts[32];
    time_t t = time(nullptr);
    strftime(ts, sizeof ts, "%Y%m%d-%H%M%S", localtime(&t));
    const auto name = std::string(ts) + "-" + why;
    ec.clear();
    fs::path dst;
    for (unsigned suffix = 1; !ec; ++suffix) {
        dst = base / (suffix == 1 ? name : name + "-" + std::to_string(suffix));
        if (fs::create_directory(dst, ec)) break;
    }
    if (ec) {
        if (ok) *ok = false;
        return {};
    }
    bool whole = true;
    for (auto& f : files) {
        std::error_code ce = fe10::fileStep([&](std::error_code& e) {
            fs::copy_file(f, dst / f.filename(), fs::copy_options::skip_existing, e);
        });
        fe10::makeWritable(dst / f.filename());   /* or an old backup could not be removed */
        if (ce || !sameFile(f, dst / f.filename())) {
            whole = false;
            fprintf(stderr, "fe10: save backup of %s FAILED (%s)\n", f.string().c_str(), ce.message().c_str());
            fs::remove(dst / f.filename(), ec);   /* no half copy */
        }
    }
    if (!whole) {   /* an incomplete copy never pushes out an older, whole one */
        if (ok) *ok = false;   /* the caller stops */
        else if (fs::exists(dst / "FE10_US.dat", ec)) return dst.string();   /* the saves themselves are in it */
        fs::remove_all(dst, ec);   /* worth nothing, and it would count among the 60 */
        return {};
    }
    fprintf(stderr, "fe10: save backup %s (%zu files)\n", dst.string().c_str(), files.size());
    dirs.push_back(dst);
    // Keep the selected source available even when it is the oldest backup.
    while (dirs.size() > 60 && !recovery) {
        fs::remove_all(dirs.front(), ec);
        dirs.erase(dirs.begin());
    }
    return dst.string();
}
const std::string& localRoot() {
    static const std::string root = [] {
        const char* e = getenv("FE10_NAND_DIR");
        std::string s;
        if (e && *e) s = e;
        else {
#ifdef _WIN32
            const char* ud = getenv("FE10_USER_DIR");
            if (ud && *ud) s = std::string(ud) + "\\nand";
            else {
                const char* a = getenv("APPDATA");
                if (a && *a) s = std::string(a) + "\\fe10_host\\nand";
                else {
                    const char* u = getenv("USERPROFILE");
                    s = std::string(u && *u ? u : ".") + "\\fe10_host\\nand";
                }
            }
#elif defined(__linux__)
            s = std::string(fe10_user_dir()) + "/nand";
#else
            const char* h = getenv("HOME");
            s = std::string(h ? h : ".") + "/Library/Application Support/fe10_host/nand";
#endif
        }
        return s;
    }();
    return root;
}
const std::string& root() {
    static const bool initialized = [] {
        applyTemplate(localRoot());
        backupSaves(localRoot(), "start");
        return true;
    }();
    return localRoot();
}
std::string nandPath(const char* p) {
    std::string s = p && p[0] == '/' ? std::string(p) : gCwd + "/" + (p ? p : "");
    return s;
}
const std::string& gameRoot() {
    // The launcher also reads root() for local import/export. Only game NAND calls sync.
    static const auto& path = []() -> const std::string& {
        const auto& local = root();
        fe10_cloud_init((local + kHome).c_str());
        return local;
    }();
    return path;
}
std::string hostPath(const char* p) { return gameRoot() + nandPath(p); }
void mkdirs(const std::string& path) {
    for (size_t i = 1; i < path.size(); i++) {
#ifdef _WIN32
        if (i == 2 && path.size() >= 2 && path[1] == ':') continue;
        if (path[i] == '/' || path[i] == '\\') _mkdir(path.substr(0, i).c_str());
#else
        if (path[i] == '/') mkdir(path.substr(0, i).c_str(), 0755);
#endif
    }
#ifdef _WIN32
    _mkdir(path.c_str());
#else
    mkdir(path.c_str(), 0755);
#endif
}
bool trace() {
    static bool t = getenv("FE10_TRACE_NAND") != nullptr;
    return t;
}
/* from -> to, replacing it. Windows refuses while another program has the file open (virus scanner,
   cloud client): like every step here it is tried again for up to a second (replacefile.h). */
bool replaceFile(const std::string& from, const std::string& to) {
    std::error_code ec = fe10::replaceFile(from, to);
    if (!ec) return true;
    fprintf(stderr, "fe10: cannot replace %s (%s)\n", to.c_str(), ec.message().c_str());
    return false;
}
/* Retry or Quit; true = Retry */
bool askRetry(const std::string& msg) {
    const char* title = "Radiant Dawn: save file";
    bool retry = true;
#ifdef _WIN32
    /* MB_RETRYCANCEL with our own button names */
    HHOOK hook = SetWindowsHookExA(WH_CBT, [](int code, WPARAM w, LPARAM l) -> LRESULT {
        if (code == HCBT_ACTIVATE && GetDlgItem((HWND)w, IDRETRY)) {
            SetDlgItemTextA((HWND)w, IDRETRY, "Retry");
            SetDlgItemTextA((HWND)w, IDCANCEL, "Quit");
        }
        return CallNextHookEx(nullptr, code, w, l);
    }, nullptr, GetCurrentThreadId());
    retry = MessageBoxA(nullptr, msg.c_str(), title, MB_RETRYCANCEL | MB_ICONWARNING | MB_SETFOREGROUND | MB_TOPMOST) != IDCANCEL;
    if (hook) UnhookWindowsHookEx(hook);
#elif defined(__linux__)
    const SDL_MessageBoxButtonData bt[] = {{SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, 0, "Retry"},
                                           {SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, 1, "Quit"}};
    SDL_MessageBoxData d = {};
    d.flags = SDL_MESSAGEBOX_WARNING;
    d.title = title;
    d.message = msg.c_str();
    d.numbuttons = 2;
    d.buttons = bt;
    int r = 0;
    if (SDL_ShowMessageBox(&d, &r)) retry = r != 1;
#elif defined(__APPLE__) && !defined(FE10_IOS)
    CFStringRef t = CFStringCreateWithCString(nullptr, title, kCFStringEncodingUTF8);
    CFStringRef m = CFStringCreateWithCString(nullptr, msg.c_str(), kCFStringEncodingUTF8);
    CFOptionFlags r = kCFUserNotificationDefaultResponse;
    if (CFUserNotificationDisplayAlert(0, kCFUserNotificationCautionAlertLevel, nullptr, nullptr, nullptr, t, m, CFSTR("Retry"),
                                       CFSTR("Quit"), nullptr, &r) == 0)
        retry = (r & 3) != kCFUserNotificationAlternateResponse;
    if (t) CFRelease(t);
    if (m) CFRelease(m);
#else
    (void)msg;
    (void)title;
#endif
    return retry;
}
/* A save file is there but cannot be read (another program holds it, no permission). Never reported
   as "no such file": the game would offer to create a new one and delete the real one. The game's save
   jobs start again on NAND_BUSY; after 5 s of that the player is asked. */
std::chrono::steady_clock::time_point gBusySince;
bool gBusy = false;
int32_t busy(std::string path, const std::string& why) {
    for (size_t k; (k = path.find("/./")) != std::string::npos;) path.erase(k, 2);   /* NAND paths keep "./" */
    auto now = std::chrono::steady_clock::now();
    if (!gBusy) {
        gBusy = true;
        gBusySince = now;
        fprintf(stderr, "fe10: cannot read %s (%s), trying again\n", path.c_str(), why.c_str());
    } else if (now - gBusySince >= std::chrono::seconds(5)) {
        fprintf(stderr, "fe10: %s still cannot be read (%s), asking the player\n", path.c_str(), why.c_str());
        bool retry = true;
        /* a thread of its own: the game's threads have small stacks */
        std::thread([&] {
            retry = askRetry("The save file cannot be read:\n" + path + "\n(" + why + ")\n\nIt may be in use by another program, for "
                             "example a virus scanner, a backup or a sync program. Your saves have not been changed.\n\n"
                             "Close the other program and choose Retry, or quit the game.");
        }).join();
        if (!retry) {
            fprintf(stderr, "fe10: quit, the save file could not be read\n");
            fflush(nullptr);
            fe10_exit_now();
        }
        gBusySince = std::chrono::steady_clock::now();
    }
    fe10::fileWait();
    return NAND_BUSY;
}
bool readOnly(const std::string& file) {
#ifdef _WIN32
    std::error_code ec;
    const fs::perms p = fs::status(file, ec).permissions();
    return !ec && (p & fs::perms::owner_write) == fs::perms::none;
#else
    return access(file.c_str(), W_OK) != 0;
#endif
}
int32_t openFile(const char* p, void* info, uint8_t mode, bool safe);
FILE* fileOf(const void* info) {
    int32_t fd = *(const int32_t*)info;
    return fd >= 0 && (size_t)fd < gFiles.size() ? gFiles[fd] : nullptr;
}
int32_t openFile(const char* p, void* info, uint8_t mode, bool safe) {
    std::string h = hostPath(p);
    if (mode != 1) {   /* about to write a save: keep the state before it (10 minutes apart) */
        static time_t last;
        if (time(nullptr) - last >= 600) {
            last = time(nullptr);
            backupSaves(root(), "write");
        }
    }
    SafeCopy c;
    if (safe) {
        std::error_code ec;
        if (!fs::exists(h, ec)) safe = false;   /* the open below reports it */
        else if (readOnly(h)) {   /* set by the player: the replacing step of the safe close would ignore it, except on Windows */
            fprintf(stderr, "fe10: cannot write %s (read-only)\n", h.c_str());
            return NAND_FATAL;
        } else {
            c.tmp = h + ".safe.fe10tmp";
            fe10::makeWritable(c.tmp);   /* one left by an earlier version from a read-only file */
            ec = fe10::fileStep([&](std::error_code& e) {
                fs::copy_file(h, c.tmp, fs::copy_options::overwrite_existing, e);
            });
            fe10::makeWritable(c.tmp);
            if (ec) {
                fprintf(stderr, "fe10: cannot copy %s before writing it (%s)\n", h.c_str(), ec.message().c_str());
                fe10::removeFile(c.tmp);
                return NAND_FATAL;
            }
        }
    }
    FILE* f = fe10::openFile(safe ? c.tmp : h, mode == 1 ? "rb" : "r+b");
    const int err = errno;
    if (trace()) fprintf(stderr, "fe10: NAND%sOpen %s mode %d -> %s\n", safe ? "Safe" : "", nandPath(p).c_str(), mode, f ? "ok" : err == ENOENT ? "noexists" : "failed");
    if (!f) {
        if (err == ENOENT) return NAND_NOEXISTS;
        if (mode == 1) return busy(h, strerror(err));
        fprintf(stderr, "fe10: cannot open %s for writing (%s)\n", h.c_str(), strerror(err));
        if (safe) fe10::removeFile(c.tmp);
        return NAND_FATAL;   /* the game says that it could not save */
    }
    std::error_code se;
    if (mode == 1 && fs::file_size(h, se) == 0 && !se) {
        /* left behind when creating it was interrupted: nothing in it, and the game would wait forever */
        fclose(f);
        fprintf(stderr, "fe10: %s is empty, taken as missing\n", h.c_str());
        return NAND_NOEXISTS;
    }
    gFiles.push_back(f);
    gPaths.push_back(h);
    gSafe.push_back(c);
    memset(info, 0, 0x8C);
    *(int32_t*)info = (int32_t)gFiles.size() - 1;
    *((uint8_t*)info + 0x88) = mode;
    return NAND_OK;
}
} // namespace

extern "C" {
typedef void (*NANDCallback)(int32_t, void*);

int32_t NANDGetHomeDir(char* out) {
    strcpy(out, kHome);
    mkdirs(gameRoot() + kHome);
    return NAND_OK;
}
int32_t NANDChangeDir(const char* p) {
    gCwd = nandPath(p);
    return NAND_OK;
}
int32_t NANDCreate(const char* p, uint8_t, uint8_t) {
    std::string h = hostPath(p);
    struct stat st;
    if (stat(h.c_str(), &st) == 0) return NAND_EXISTS;
    size_t slash = h.find_last_of("/\\");
    if (slash != std::string::npos) mkdirs(h.substr(0, slash));
    FILE* f = fe10::openFile(h, "wb");
    if (trace()) fprintf(stderr, "fe10: NANDCreate %s -> %s\n", nandPath(p).c_str(), f ? "ok" : "fail");
    if (!f) return NAND_FATAL;
    fclose(f);
    return NAND_OK;
}
int32_t NANDDelete(const char* p) {
    if (trace()) fprintf(stderr, "fe10: NANDDelete %s\n", nandPath(p).c_str());
    const std::string h = hostPath(p);
    std::error_code ec;
    if (!fs::exists(h, ec) && !ec) return NAND_NOEXISTS;
    /* the game deletes a save file only to create a new one: never without a copy */
    bool ok = true;
    backupSaves(root(), "delete", true, &ok);
    if (!ok) return busy(h, "no backup copy could be made");
    ec = fe10::removeFile(h);
    if (ec) return busy(h, ec.message());
    gBusy = false;
    return NAND_OK;
}
int32_t NANDOpen(const char* p, void* info, uint8_t mode) { return openFile(p, info, mode, false); }
/* As on the Wii, a safe open for writing works on a copy and the safe close puts it in place of the
   file in one step: a game that dies between the two writes of a save leaves the old save whole. */
int32_t NANDSafeOpen(const char* p, void* info, uint8_t mode, void*, uint32_t) { return openFile(p, info, mode, mode != 1); }
int32_t NANDClose(void* info) {
    FILE* f = fileOf(info);
    if (trace()) fprintf(stderr, "fe10: NANDClose fd %d mode %d%s\n", *(int32_t*)info, *((uint8_t*)info + 0x88), f ? "" : " (invalid)");
    if (!f) return NAND_INVALID;
    int32_t fd = *(int32_t*)info;
    SafeCopy& c = gSafe[fd];
    int32_t res = NAND_OK;
    if (c.tmp.empty()) fclose(f);
    else {
        bool ok = c.ok && fflush(f) == 0;
#ifdef _WIN32
        ok = ok && _commit(_fileno(f)) == 0;
#else
        ok = ok && fsync(fileno(f)) == 0;
#endif
        ok &= fclose(f) == 0;
        if (!ok || !replaceFile(c.tmp, gPaths[fd])) {
            fprintf(stderr, "fe10: %s not saved, the file keeps its old contents\n", gPaths[fd].c_str());
            fe10::removeFile(c.tmp);
            res = NAND_FATAL;
        }
        c.tmp.clear();
    }
    gFiles[fd] = nullptr;
    const bool committed = res == NAND_OK && *((uint8_t*)info + 0x88) != 1;
    if (committed) fe10_cloud_saved(gPaths[fd].c_str());
    if (const Fe10NandObserver* o = gObserver.load()) o->close(fd, committed);
    *(int32_t*)info = -1;
    return res;
}
int32_t NANDSafeClose(void* info) { return NANDClose(info); }
int32_t NANDRead(void* info, void* buf, uint32_t len) {
    FILE* f = fileOf(info);
    if (!f) return NAND_INVALID;
    const long at = ftell(f);
    errno = 0;
    size_t n = fread(buf, 1, len, f);
    if (trace()) fprintf(stderr, "fe10: NANDRead %u at 0x%lx -> %zu\n", len, at, n);
    if (const Fe10NandObserver* o = gObserver.load()) o->read(*(int32_t*)info, gPaths[*(int32_t*)info].c_str(), at, buf, n);
    if (n < len && ferror(f)) {   /* opened, but the contents are locked */
        const int err = errno;
        clearerr(f);
        return busy(gPaths[*(int32_t*)info], strerror(err));
    }
    gBusy = false;
    return (int32_t)n;
}
int32_t NANDReadAsync(void* info, void* buf, uint32_t len, NANDCallback cb, void* block) {
    int32_t r = NANDRead(info, buf, len);
    if (cb) cb(r, block);
    return NAND_OK;
}
int32_t NANDWrite(void* info, const void* buf, uint32_t len) {
    FILE* f = fileOf(info);
    if (!f) return NAND_INVALID;
    const long at = ftell(f);
    size_t n = fwrite(buf, 1, len, f);
    if (fflush(f) != 0 || n != len) gSafe[*(int32_t*)info].ok = false;
    if (trace()) fprintf(stderr, "fe10: NANDWrite %u at 0x%lx -> %zu\n", len, at, n);
    if (const Fe10NandObserver* o = gObserver.load()) o->write(*(int32_t*)info, gPaths[*(int32_t*)info].c_str(), at, buf, n);
    return (int32_t)n;
}
int32_t NANDSeek(void* info, int32_t off, int32_t whence) {
    FILE* f = fileOf(info);
    if (!f) return NAND_INVALID;
    if (fseek(f, off, whence == 0 ? SEEK_SET : whence == 1 ? SEEK_CUR : SEEK_END)) return NAND_INVALID;
    return (int32_t)ftell(f);
}
/* user data of a command block: kept on the host side (the pointer may be 64-bit) */
int32_t NANDSetUserData(void* block, void* data) {
    gUser[block] = data;
    return NAND_OK;
}
void* NANDGetUserData(const void* block) {
    auto it = gUser.find(block);
    return it == gUser.end() ? nullptr : it->second;
}
int32_t NANDCheck(uint32_t, uint32_t, uint32_t* answer) {
    *answer = 0;
    return NAND_OK;
}
/* NANDBanner (0xF0A0 bytes): signature 'WIBN', flag, then title/comment UTF-16 (BE, as the
   game passes them) */
void NANDInitBanner(void* banner, uint32_t flag, const uint16_t* title, const uint16_t* comment) {
    uint8_t* b = (uint8_t*)banner;
    memset(b, 0, 0xF0A0);
    b[0] = 'W'; b[1] = 'I'; b[2] = 'B'; b[3] = 'N';
    b[4] = (uint8_t)(flag >> 24); b[5] = (uint8_t)(flag >> 16); b[6] = (uint8_t)(flag >> 8); b[7] = (uint8_t)flag;
    for (int i = 0; i < 32 && title && title[i]; i++) memcpy(b + 0x20 + 2 * i, &title[i], 2);
    for (int i = 0; i < 32 && comment && comment[i]; i++) memcpy(b + 0x60 + 2 * i, &comment[i], 2);
}
}

/* save export / import (savetransfer.cpp) */
extern "C" void fe10_nand_set_observer(const Fe10NandObserver* observer) { gObserver.store(observer); }

extern "C" const char* fe10_nand_local_data_dir(void) {
    static const std::string d = localRoot() + kHome;
    return d.c_str();
}
extern "C" const char* fe10_nand_data_dir(void) {
    root(); // Preserve normal save initialization.
    return fe10_nand_local_data_dir();
}
extern "C" const char* fe10_nand_backup_dir(void) {
    static const std::string folder = backupDir(localRoot()).string();
    return folder.c_str();
}
/* 1 while the game has a save file open (an import must wait) */
extern "C" int fe10_nand_busy(void) {
    for (FILE* f : gFiles)
        if (f) return 1;
    return 0;
}
/* back up the save files now (even in test runs); writes the backup folder to out; returns 0 when
   a file could not be copied */
extern "C" int fe10_nand_backup(const char* why, char* out, int size) {
    bool ok = true;
    std::string d = backupSaves(root(), why, true, &ok);
    if (out && size > 0) snprintf(out, size, "%s", d.c_str());
    return ok ? 1 : 0;
}
extern "C" int fe10_nand_backup_before_restore(char* out, int size) {
    bool ok = true;
    std::string folder = backupSaves(localRoot(), "restore", true, &ok, true);
    if (out && size > 0) {
        *out = '\0';
        if (folder.size() >= static_cast<size_t>(size)) return 0;
        std::memcpy(out, folder.c_str(), folder.size() + 1);
    }
    return ok ? 1 : 0;
}

