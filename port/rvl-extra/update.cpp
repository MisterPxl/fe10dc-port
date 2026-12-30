/* update.cpp: "Updates" in the mod menu (docs/port/UPDATE.md). The game goes online only when the
 * player presses "Check for Updates" or "Install", or has switched on "Check at Start".
 *
 * tools/mods/app_update.py (run with the package's Python) asks GitHub, downloads and checks the
 * package and lays the new files out in <game folder>/.ferd-update/new. The rest is done here:
 *
 *   install   the entries of new/ take the place of those in the game folder, which go to old/
 *             (AppImage: one file; Mac: the .app; Windows: what lies next to fe10_host.exe). A
 *             running program can be renamed on all three systems, and one that can be started
 *             lies in the game folder all the time (swapEntry). Never touched: "Radiant
 *             Dawn Data" and anything the package does not hold. Then the game restarts.
 *   confirm   the new version ran kConfirmFrames game frames: old/ is deleted.
 *   roll back the new version was started once and neither got that far nor was closed by the
 *             player: at its next start it puts the old files back and starts them.
 *
 * <user dir>/update-state.ini remembers this between the starts:
 *   state = pending | failed, from, to = versions, dir = game folder, starts = 0 | 1
 *
 * Tests: FE10_UPDATE_API=http://127.0.0.1:PORT (app_update.py), FE10_UPDATE_AUTO=check,install
 * (presses the entries), FE10_UPDATE_CRASH=1 (a new version dies during its first start).
 */
#include <imgui.h>

#include <SDL3/SDL_error.h>
#include <SDL3/SDL_iostream.h>
#include <SDL3/SDL_misc.h>
#include <SDL3/SDL_process.h>
#include <SDL3/SDL_timer.h>

#include "fe10/gamemenu.h"
#include "fe10/mods.h"
#include "fe10/setup.h"
#include "fe10/update.h"

#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#if defined(__APPLE__)
#include <mach-o/dyld.h>
#include <stdio.h>   /* renamex_np */
#elif defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#endif
#ifndef _WIN32
#include <unistd.h>
#endif

namespace fs = std::filesystem;

extern "C" void fe10_restart_updated(void);   /* savetransfer.cpp: does not return */
extern "C" int fe10_bmgen_running(void);      /* modtools.cpp */

namespace {

constexpr const char* kWork = ".ferd-update";            /* app_update.py WORK */
constexpr const char* kData = "Radiant Dawn Data";    /* app_update.py DATA */
constexpr const char* kProgram = "fe10_host.exe";
constexpr const char* kPage = "https://github.com/Cenzo239/fe10dc-port/releases/latest";
constexpr int kConfirmFrames = 600;                       /* about 10 s of the game */

/* ---- the installed game ---- */

struct App {
    fs::path dir;       /* the folder it lies in; empty: not a release package (a checkout, or a
                           package built with the player's own game or mods in it: a release
                           would throw them away) */
    std::string name;   /* its entry there: AppImage / .app; "" on Windows (several) */
};
App findApp() {
    App a;
#if defined(FE10_PRELAUNCH)
    /* the releases on kPage come without the launcher: never put one in the place of this build */
#elif defined(__APPLE__)
    char p[4096];
    uint32_t n = sizeof p;
    if (_NSGetExecutablePath(p, &n) != 0) return a;
    std::error_code ec;
    fs::path exe = fs::weakly_canonical(p, ec), app = exe.parent_path().parent_path().parent_path();
    if (ec || app.extension() != ".app") return a;
    const fs::path res = app / "Contents" / "Resources";
    if (!fs::is_directory(res / "modbuilder", ec) || fs::exists(res / "mods", ec) || fs::exists(res / "game", ec)) return a;
    a.dir = app.parent_path();
    a.name = app.filename().string();
#elif defined(_WIN32)
    wchar_t w[4096];
    DWORD n = GetModuleFileNameW(nullptr, w, 4096);
    std::error_code ec;
    if (!n || n >= 4096) return a;
    fs::path exe(w);
    /* a swap that was killed can leave modbuilder in old/ only: still our package, or nothing would
       ever put it back (fe10_update_boot) */
    const fs::path d = exe.parent_path();
    if (exe.filename() == kProgram && (fs::is_directory(d / "modbuilder", ec) || fs::is_directory(d / kWork / "old" / "modbuilder", ec)))
        a.dir = d;
#else
    /* the variables may come from another AppImage that started this program */
    const char *ai = getenv("APPIMAGE"), *mnt = getenv("APPDIR");
    std::error_code ec;
    fs::path exe = fs::read_symlink("/proc/self/exe", ec);
    if (ec || !ai || !*ai || !mnt || !*mnt) return a;
    if (exe.string().rfind(std::string(mnt) + "/", 0) != 0 || !fs::is_regular_file(ai, ec)) return a;
    const fs::path share = fs::path(mnt) / "usr" / "share" / "radiant-dawn";
    /* package.sh always makes the folder "mods"; it is empty in a release */
    if (!fs::is_directory(share / "modbuilder", ec) || (fs::exists(share / "mods", ec) && !fs::is_empty(share / "mods", ec))) return a;
    a.dir = fs::path(ai).parent_path();
    a.name = fs::path(ai).filename().string();
#endif
    return a;
}
const App& app() {
    static const App a = findApp();
    return a;
}
fs::path workDir() { return app().dir / kWork; }

/* can the game replace itself where it lies? (a read-only folder, the mounted .dmg, a Mac app
   that was not moved out of Downloads yet) */
bool replaceable() {
    if (app().dir.empty()) return false;
    std::error_code ec;
    const fs::path t = app().dir / ".ferd-write-test";
    fs::remove(t, ec);
    if (!fs::create_directory(t, ec) || ec) return false;
    fs::remove(t, ec);
    return !ec;
}

/* ---- update-state.ini ---- */

using State = std::map<std::string, std::string>;
fs::path statePath() { return fs::path(fe10_user_dir()) / "update-state.ini"; }
State readState() {
    State s;
    std::ifstream f(statePath());
    for (std::string l; std::getline(f, l);) {
        if (!l.empty() && l.back() == '\r') l.pop_back();
        if (size_t e = l.find(" = "); e != std::string::npos) s[l.substr(0, e)] = l.substr(e + 3);
    }
    return s;
}
bool writeState(const State& s) {
    std::error_code ec;
    fs::path p = statePath(), t = p;
    t += ".tmp";
    {
        std::ofstream f(t, std::ios::binary | std::ios::trunc);
        for (auto& [k, v] : s) f << k << " = " << v << "\n";
        if (!f.flush()) return false;
    }
    fs::rename(t, p, ec);   /* replaces, on Windows too */
    return !ec;
}
void clearState() {
    std::error_code ec;
    fs::remove(statePath(), ec);
}
std::atomic<bool> gPending{false};   /* this is the first start of a new version */

/* ---- swapping ---- */

/* The program must never be missing from the game folder: with it gone nobody can start the game any
   more, and nothing puts the old files back. So one entry changes place in a single step where the
   system has one (Linux: a rename over the old AppImage, Mac: RENAME_SWAP), and on Windows, where a
   running program cannot be replaced, only once both files are ours (Grip). */
constexpr int kTries = 40;   /* x 100 ms: a virus scanner may hold a fresh file for a moment (Windows) */

bool failed(const fs::path& what, const std::error_code& ec, std::string& err) {
    err = what.filename().string() + ": " + ec.message();
    fprintf(stderr, "fe10-update: cannot move %s\n", err.c_str());
    return false;
}
#ifdef _WIN32
/* An entry opened for renaming. While it is open nobody else can open the file in a way that keeps
   it from being renamed (that needs a share mode without DELETE, which our open handle refuses). So
   once the old and the new file are held, the two renames cannot be held up. This is true for files;
   a folder can still be held through a file in it. */
class Grip {
    HANDLE h = INVALID_HANDLE_VALUE;
public:
    Grip() = default;
    Grip(const Grip&) = delete;
    Grip& operator=(const Grip&) = delete;
    ~Grip() { if (h != INVALID_HANDLE_VALUE) CloseHandle(h); }
    bool open(const fs::path& p, int tries, std::error_code& ec) {
        for (int k = 0;; k++) {
            h = CreateFileW(p.c_str(), DELETE | SYNCHRONIZE, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                            OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OPEN_REPARSE_POINT, nullptr);
            if (h != INVALID_HANDLE_VALUE) return true;
            ec.assign((int)GetLastError(), std::system_category());
            if (k + 1 >= tries) return false;
            Sleep(100);
        }
    }
    bool move(const fs::path& to, int tries, std::error_code& ec) {   /* never replaces */
        const std::wstring n = fs::path(to).make_preferred().wstring();
        std::vector<uint64_t> b((sizeof(FILE_RENAME_INFO) + n.size() * sizeof(wchar_t)) / 8 + 2);
        auto* i = reinterpret_cast<FILE_RENAME_INFO*>(b.data());
        i->FileNameLength = (DWORD)(n.size() * sizeof(wchar_t));
        memcpy(i->FileName, n.data(), i->FileNameLength);
        for (int k = 0;; k++) {
            if (SetFileInformationByHandle(h, FileRenameInfo, i, (DWORD)(b.size() * 8))) return true;
            ec.assign((int)GetLastError(), std::system_category());
            if (k + 1 >= tries) return false;
            Sleep(100);
        }
    }
};
/* the last way to get a file back to its place */
bool copyBack(const fs::path& from, const fs::path& to) {
    std::error_code ec;
    if (!fs::is_regular_file(from, ec) || !fs::copy_file(from, to, ec) || ec) return false;
    fprintf(stderr, "fe10-update: %s copied back\n", to.filename().string().c_str());
    return true;
}
#endif
/* `from` takes the place of `at`, which goes to `away` (nothing lies there). false: `at` is as it was */
bool swapEntry(const fs::path& from, const fs::path& at, const fs::path& away, int tries, std::string& err) {
    std::error_code ec, e2;
    const bool had = fs::exists(fs::symlink_status(at, ec));
#ifdef _WIN32
    Grip a, b;
    if (!b.open(from, tries, ec)) return failed(from, ec, err);
    if (had && !a.open(at, tries, ec)) return failed(at, ec, err);
    if (had && !a.move(away, tries, ec)) return failed(at, ec, err);
    if (b.move(at, tries, ec)) return true;
    if (had && !a.move(at, kTries, e2)) copyBack(away, at);
    return failed(from, ec, err);
#else
    (void)tries;
    if (had && !fs::is_directory(fs::symlink_status(at, ec))) {
        /* a second name (or a copy) for the old file, then the new one takes its name in one step */
        fs::create_hard_link(at, away, ec);
        if (ec) fs::copy_file(at, away, ec);
        if (!ec) fs::rename(from, at, ec);
        if (!ec) return true;
        fs::remove(away, e2);
        return failed(from, ec, err);
    }
#ifdef __APPLE__
    if (had && renamex_np(from.c_str(), at.c_str(), RENAME_SWAP) == 0) {
        fs::rename(from, away, ec);   /* the old one, which lies at `from` now */
        if (!ec) return true;
        renamex_np(from.c_str(), at.c_str(), RENAME_SWAP);
        return failed(at, ec, err);
    }
#endif
    /* a file system without the swap, or nothing to replace */
    if (had) fs::rename(at, away, ec);
    if (had && ec) return failed(at, ec, err);
    fs::rename(from, at, ec);
    if (!ec) return true;
    if (had) fs::rename(away, at, e2);
    return failed(from, ec, err);
#endif
}
/* the program last: until then the old one is there and can put everything back */
std::vector<std::string> entries(const fs::path& d) {
    std::vector<std::string> v;
    std::error_code ec;
    for (auto& e : fs::directory_iterator(d, ec))
        if (std::string n = e.path().filename().string(); n != kData && n != kWork) v.push_back(n);
    std::sort(v.begin(), v.end(), [](const std::string& a, const std::string& b) {
        return std::make_pair(a == kProgram, a) < std::make_pair(b == kProgram, b);
    });
    return v;
}
#ifdef _WIN32
/* the same file in both versions (most DLLs). Such a file is not swapped on Windows: between its two
   renames it is missing, and a game killed right then does not start without a DLL any more */
bool sameFile(const fs::path& a, const fs::path& b) {
    std::error_code ec;
    if (!fs::is_regular_file(fs::symlink_status(a, ec)) || !fs::is_regular_file(fs::symlink_status(b, ec))) return false;
    const auto na = fs::file_size(a, ec);
    if (ec || na != fs::file_size(b, ec) || ec) return false;
    std::ifstream f(a, std::ios::binary), g(b, std::ios::binary);
    std::vector<char> x(1 << 16), y(1 << 16);
    for (auto left = na; left > 0;) {
        const auto n = (std::streamsize)std::min<uintmax_t>(left, x.size());
        if (!f.read(x.data(), n) || !g.read(y.data(), n) || memcmp(x.data(), y.data(), (size_t)n) != 0) return false;
        left -= (uintmax_t)n;
    }
    return true;
}
#endif
/* old/ back into the game folder (what is there now goes to new/) */
bool putBack(int tries = kTries) {
    std::error_code ec;
    std::string err;
    const fs::path w = workDir();
    fs::create_directories(w / "new", ec);
    bool ok = true;
    for (const std::string& n : entries(w / "old")) {
        fs::remove_all(w / "new" / n, ec);
        if (!swapEntry(w / "old" / n, app().dir / n, w / "new" / n, tries, err)) ok = false;
    }
    return ok;
}
/* a file of the installed version is still in old/ (held for too long): the state file stays and
   nothing here deletes the folder. The running old version tries again (retryPutBack), and so does
   the next start */
std::atomic<bool> gKept{false};
bool gRetry;   /* game thread: gKept, and this is the old version */
bool swapIn(std::string& err) {
    std::error_code ec;
    const fs::path w = workDir();
    std::vector<std::string> names = entries(w / "new");
#ifdef _WIN32
    std::erase_if(names, [&](const std::string& n) { return n != kProgram && sameFile(w / "new" / n, app().dir / n); });
#endif
    if (names.empty()) {
        err = "the new files are gone";
        return false;
    }
    fs::remove_all(w / "old", ec);
    fs::create_directories(w / "old", ec);
    if (!fs::is_empty(w / "old", ec) || ec) {
        err = "old files are in the way";
        return false;
    }
#ifdef _WIN32
    /* everything in hand before the first one moves; held until all is done or back */
    const auto held = std::make_unique<Grip[]>(names.size() * 2);
    for (size_t i = 0; i < names.size(); i++) {
        const fs::path from = w / "new" / names[i], at = app().dir / names[i];
        if (!held[i * 2].open(from, kTries, ec)) return failed(from, ec, err);
        if (fs::exists(fs::symlink_status(at, ec)) && !held[i * 2 + 1].open(at, kTries, ec)) return failed(at, ec, err);
    }
#endif
    for (const std::string& n : names)
        if (!swapEntry(w / "new" / n, app().dir / n, w / "old" / n, kTries, err)) {
            gKept = gRetry = !putBack();
            return false;
        }
    return true;
}

/* ---- asking and downloading: app_update.py in a thread ---- */

enum Phase { Idle, Checking, Newest, Available, Loading, Ready, Failed };
struct Status {
    Phase phase = Idle;
    std::string version, url, error;
    std::vector<std::string> notes;
    long long size = 0, done = 0;
    bool verifying = false;
};
std::mutex gLock;
Status gStatus;                      /* gLock */
std::atomic<bool> gBusy{false};
std::string gRolledBack;             /* boot: the version that did not start (game thread) */
int gFrame, gPageFrame = -100;       /* game thread */

Status status() {
    std::lock_guard<std::mutex> g(gLock);
    return gStatus;
}

void handleLine(const std::string& l, std::vector<std::string>& notes, std::string& url) {
    std::lock_guard<std::mutex> g(gLock);
    char v[32] = "";
    long long a = 0, b = 0;
    if (l.rfind("NOTE ", 0) == 0) {
        notes.push_back(l.substr(5));
    } else if (l.rfind("URL ", 0) == 0) {
        url = l.substr(4);
    } else if (sscanf(l.c_str(), "FOUND %31s %lld", v, &a) == 2) {
        gStatus = {};
        gStatus.phase = Available;
        gStatus.version = v;
        gStatus.size = a;
        gStatus.notes = notes;
        gStatus.url = url;
    } else if (l == "NONE") {
        gStatus = {};
        gStatus.phase = Newest;
    } else if (l.rfind("FAIL ", 0) == 0) {
        gStatus.phase = Failed;
        gStatus.error = l.substr(5);
    } else if (sscanf(l.c_str(), "PROGRESS %lld %lld", &a, &b) == 2) {
        gStatus.done = a;
    } else if (l == "CHECKING") {
        gStatus.verifying = true;
    } else if (l == "READY") {
        gStatus.phase = Ready;
    }
}

void runScript(std::vector<std::string> args) {
    std::vector<const char*> av;
    for (auto& s : args) av.push_back(s.c_str());
    av.push_back(nullptr);
    SDL_PropertiesID p = SDL_CreateProperties();
    SDL_SetPointerProperty(p, SDL_PROP_PROCESS_CREATE_ARGS_POINTER, (void*)av.data());
    SDL_SetNumberProperty(p, SDL_PROP_PROCESS_CREATE_STDIN_NUMBER, SDL_PROCESS_STDIO_NULL);
    SDL_SetNumberProperty(p, SDL_PROP_PROCESS_CREATE_STDOUT_NUMBER, SDL_PROCESS_STDIO_APP);
    SDL_SetBooleanProperty(p, SDL_PROP_PROCESS_CREATE_STDERR_TO_STDOUT_BOOLEAN, true);
    SDL_SetBooleanProperty(p, SDL_PROP_PROCESS_CREATE_BACKGROUND_BOOLEAN, true);   /* Windows: no console window */
    SDL_Process* proc = SDL_CreateProcessWithProperties(p);
    SDL_DestroyProperties(p);
    if (!proc) fprintf(stderr, "fe10-update: cannot start %s: %s\n", args[0].c_str(), SDL_GetError());
    std::vector<std::string> notes;
    std::string buf, url;
    bool ended = false;
    for (SDL_IOStream* io = proc ? SDL_GetProcessOutput(proc) : nullptr; io;) {
        char tmp[4096];
        size_t n = SDL_ReadIO(io, tmp, sizeof tmp);
        if (!n) {
            if (ended || SDL_GetIOStatus(io) == SDL_IO_STATUS_EOF) break;
            int code;
            ended = SDL_WaitProcess(proc, false, &code);   /* one more read: its last lines */
            if (!ended) SDL_Delay(30);
            continue;
        }
        buf.append(tmp, n);
        for (size_t nl; (nl = buf.find('\n')) != std::string::npos; buf.erase(0, nl + 1)) {
            std::string l = buf.substr(0, nl);
            if (!l.empty() && l.back() == '\r') l.pop_back();
            if (l.rfind("PROGRESS ", 0) != 0 && l.rfind("NOTE ", 0) != 0) fprintf(stderr, "fe10-update: %s\n", l.c_str());
            handleLine(l, notes, url);
        }
    }
    if (proc) SDL_DestroyProcess(proc);
    {
        std::lock_guard<std::mutex> g(gLock);
        if (gStatus.phase == Checking || gStatus.phase == Loading) {
            gStatus.phase = Failed;
            gStatus.error = "The updater could not be started.";
        }
    }
    gBusy = false;
}

/* a mod is being made by the scripts in the package: they must not be moved away under it */
bool building() {
    const int st = fe10_modbuild_state();
    return st == FE10_BUILD_RUNNING || st == FE10_BUILD_MOVIES || fe10_bmgen_running();
}

bool start(const char* what, const std::string& want = {}) {
    if (gBusy.exchange(true)) return false;
    const std::string py = fe10_modbuilder_python();
    const fs::path dir = fs::path(fe10_modbuilder_dir()) / "tools" / "mods";
#if defined(__APPLE__)
    const char* platform = "macos";
#elif defined(_WIN32)
    const char* platform = "windows";
#else
    const char* platform = "linux";
#endif
    std::vector<std::string> a = {py, "-B", "-I", "-X", "utf8", (dir / "app_update.py").string(), what,
                                  "--version", fe10_version(), "--platform", platform, "--tmp", fe10_user_dir()};
    if (!want.empty()) {
        a.insert(a.end(), {"--want", want, "--dir", app().dir.string()});
        if (!app().name.empty()) a.insert(a.end(), {"--name", app().name});
    }
    std::thread(runScript, a).detach();
    return true;
}
void check() {
    if (gBusy || gKept) return;
    {
        std::lock_guard<std::mutex> g(gLock);
        gStatus = {};
        gStatus.phase = Checking;
    }
    gRolledBack.clear();
    if (readState()["state"] == "failed") clearState();
    start("check");
}
void install() {
    if (gBusy || gPending || gKept) return;
    std::string want;
    {
        std::lock_guard<std::mutex> g(gLock);
        if (gStatus.version.empty()) return;
        want = gStatus.version;
        gStatus.phase = Loading;
        gStatus.done = 0;
        gStatus.verifying = false;
    }
    start("fetch", want);
}
void swapAndRestart() {
    Status s = status();
    if (s.phase != Ready || gBusy || building()) return;
    std::string err;
    State st = {{"state", "pending"}, {"from", fe10_version()}, {"to", s.version}, {"dir", app().dir.string()}, {"starts", "0"}};
    if (!writeState(st)) err = "the settings folder cannot be written";
    else if (swapIn(err)) {
        fprintf(stderr, "fe10-update: version %s in place, restart\n", s.version.c_str());
        fe10_restart_updated();   /* if that fails the game ends, and the new version starts next time */
    }
    if (!gKept) {
        clearState();
        std::error_code ec;
        fs::remove_all(workDir(), ec);
    }
    std::lock_guard<std::mutex> g(gLock);
    gStatus.phase = Failed;
    gStatus.error = "The game could not replace its files (" + err + "). " +
                    (gKept ? "Another program still holds some of the old ones. The game keeps trying to put them back, "
                             "also at its next start."
                           : "Your version stays as it is.");
}
/* the old version is running and some of its files are still in old/ */
void retryPutBack() {
    if (!gRetry || !putBack(1)) return;
    gKept = gRetry = false;
    clearState();
    std::error_code ec;
    fs::remove_all(workDir(), ec);
    fprintf(stderr, "fe10-update: the old files are back\n");
    std::lock_guard<std::mutex> g(gLock);
    if (gStatus.phase == Failed) gStatus.error = "The game could not replace its files. Your version stays as it is.";
}

void openPage() {
    std::string url = status().url;
    if (url.empty()) url = kPage;
    if (!SDL_OpenURL(url.c_str())) fprintf(stderr, "fe10-update: %s: %s\n", url.c_str(), SDL_GetError());
}

std::string rolledBackText() {
    return "Version " + gRolledBack + " did not start properly. Version " + fe10_version() + " is back.";
}
std::string loadingText(const Status& s) {
    if (s.verifying) return "Checking version " + s.version + "...";
    const int pc = s.size > 0 ? (int)std::min(100LL, s.done * 100 / s.size) : 0;
    return "Downloading version " + s.version + ": " + std::to_string(pc) + " %";
}
const char kBuilding[] = "Your mods are being made right now. The update can be installed as soon as they are done.";
const char kOnline[] = "Asks GitHub whether there is a newer version. Without this the game never goes online.";
const char kAuto[] = "Asks GitHub once at every start of the game and shows a note when there is a newer version. "
                     "Nothing is downloaded by itself.";
}  // namespace

/* the mod menu page "Updates" (gamemenu.cpp) */
void fe10_rows_updates(GRows& r) {
    gPageFrame = gFrame;
    const Status s = status();
    r.push_back(grow_info(std::string("Installed: version ") + fe10_version()));
    if (!gRolledBack.empty()) r.push_back(grow_info(rolledBackText(), true));
    static bool sCan;
    static int sAge;
    if (sAge-- <= 0) sCan = replaceable(), sAge = 300;   /* the page is built every frame */
    GRow page = grow_action("Open the Download Page", openPage, "Opens the game's release page on GitHub in your browser.");
    switch (s.phase) {
    case Checking: {   /* where "Check for Updates" was: a second press must not reach the row below */
        GRow w = grow_action("Asking GitHub...", nullptr, "Looks for a newer version.");
        w.enabled = false;
        r.push_back(w);
        break;
    }
    case Newest:
        r.push_back(grow_info(s.error.empty() ? "This is the newest version." : s.error));
        break;
    case Failed:
        r.push_back(grow_info(s.error, true));
        break;
    case Loading: {
        r.push_back(grow_info(loadingText(s)));
        /* no way to stop it: a second press on Install must do nothing (this row takes its place) */
        GRow w = grow_action("Installing...", nullptr, "The game restarts by itself when the new version is ready.");
        w.enabled = false;
        r.push_back(w);
        break;
    }
    case Ready:
        r.push_back(grow_info("Version " + s.version + " is ready."));
        r.push_back(grow_action("Restart Now", swapAndRestart, building() ? std::string(kBuilding) :
                                "Installs version " + s.version + " and restarts the game. "
                                "Save first: what you did since your last save is lost."));
        r.back().enabled = !building();
        break;
    case Available:
        r.push_back(grow_info("Version " + s.version + " is available.", true));
        if (sCan) {
            GRow a = grow_action("Install Version " + s.version, install, building() ? std::string(kBuilding) :
                                 "Save first: the game restarts by itself after the download (" +
                                     std::to_string((s.size + (1 << 19)) >> 20) +
                                     " MB), and what you did since your last save is lost. Saves, settings and mods stay.");
            a.enabled = !gPending && !gBusy && !building();
            r.push_back(a);
        } else {
            r.push_back(grow_info(app().dir.empty() ? "This copy of the game cannot replace itself."
#ifdef __APPLE__
                                  : "The game cannot replace itself where it is now. Move it to Applications, or download "
                                    "the new version.",
#else
                                  : "The game cannot write to its own folder. Please download the new version.",
#endif
                                  true));
            r.push_back(page);
        }
        break;
    default:
        break;
    }
    if (s.phase == Idle || s.phase == Newest || s.phase == Failed) {
        GRow c = grow_action("Check for Updates", check, kOnline);
        c.enabled = !gBusy;
        r.push_back(c);
    }
    if (s.phase == Failed) r.push_back(page);
    r.push_back(grow_toggle("Check at Start", "updates.auto", kAuto));
    if (!s.notes.empty()) {
        for (const std::string& n : s.notes) {
            GRow i = grow_info(n);
            i.scroll = true;
            i.warn = n.rfind("Version ", 0) == 0;
            i.help = "What is new in version " + s.version + ".";
            r.push_back(i);
        }
    }
}

void fe10_update_menu(void) {
    const Status s = status();
    ImGui::Text("Installed: version %s", fe10_version());
    if (s.phase == Available) ImGui::Text("Version %s is available.", s.version.c_str());
    else if (s.phase == Checking) ImGui::TextUnformatted("Asking GitHub...");
    else if (s.phase == Loading) ImGui::TextUnformatted(loadingText(s).c_str());
    else if (s.phase == Newest && s.error.empty()) ImGui::TextUnformatted("This is the newest version.");
    else if (!s.error.empty()) ImGui::TextWrapped("%s", s.error.c_str());
    if (ImGui::Button("Check for Updates")) check();
    ImGui::SameLine();
    ImGui::TextDisabled("Installing: Game-style menu, page Updates");
    bool on = fe10_setting_bool("updates.auto", 0) != 0;
    if (ImGui::Checkbox("Check at start", &on)) {
        fe10_setting_set("updates.auto", on ? "on" : "off");
        fe10_settings_save();
    }
}

std::string fe10_update_value(void) {
    const Status s = status();
    return s.phase == Available || s.phase == Ready || s.phase == Loading ? s.version + " available" : "";
}
std::string fe10_update_note(void) {
    if (!gRolledBack.empty()) return rolledBackText();
    const Status s = status();
    return s.phase == Available ? "Version " + s.version + " is available: Mod Settings, Updates"
         : s.phase == Ready     ? "Version " + s.version + " is ready to install: Mod Settings, Updates"
                                : "";
}

extern "C" {

void fe10_update_boot(void) {
    State s = readState();
    if (s.empty()) return;
    if (app().dir.empty() || s["dir"] != app().dir.string()) return;   /* another copy with the same user folder */
    if (s["state"] == "failed") {
        gRolledBack = s["to"];
        return;
    }
    const std::string me = fe10_version();
    std::error_code ec;
    if (me == s["to"] && s["starts"] == "0") {
        s["starts"] = "1";
        gPending = writeState(s);
        if (getenv("FE10_UPDATE_CRASH")) _exit(70);   /* tests: as if it had crashed, without the system's crash window */
        return;
    }
    if (me == s["to"]) {   /* its last start did not get through */
        if (entries(workDir() / "old").empty()) {   /* the old files are gone: go on with this version */
            clearState();
            return;
        }
        if (!putBack()) {
            gKept = true;   /* tried again at the next start */
            return;
        }
        s["state"] = "failed";
        writeState(s);
        fprintf(stderr, "fe10-update: version %s did not start properly, back to %s\n", me.c_str(), s["from"].c_str());
        fe10_restart_updated();
        return;
    }
    /* broken off while the files were swapped, or another version was put here by hand */
    if (me == s["from"] && !putBack()) {
        gKept = gRetry = true;
        return;
    }
    clearState();
    fs::remove_all(workDir(), ec);
}

void fe10_update_clean_exit(void) {
    retryPutBack();
    if (!gPending) return;
    State s = readState();
    s["starts"] = "0";
    writeState(s);
}

void fe10_update_frame(void) {
    const int frame = ++gFrame;
    if (gRetry && frame % 120 == 0) retryPutBack();
    static bool sTidy;
    if (!sTidy && frame >= kConfirmFrames) {
        sTidy = true;
        if (gPending.exchange(false)) {
            clearState();
            fprintf(stderr, "fe10-update: version %s started properly\n", fe10_version());
        }
        /* the old version, or what a broken-off download left */
        bool only = false;   /* the one copy of modbuilder lies in old/ (findApp): not ours to delete */
#ifdef _WIN32
        std::error_code e;
        only = !app().dir.empty() && !fs::is_directory(app().dir / "modbuilder", e);
#endif
        if (!app().dir.empty() && !gBusy && !gKept && !only)
            std::thread([d = workDir()] {
                std::error_code ec;
                if (fs::is_directory(d, ec) && !gBusy) fs::remove_all(d, ec);
            }).detach();
    }
    static bool sAuto;
    if (!sAuto && frame >= 120) {
        sAuto = true;
        if (fe10_setting_bool("updates.auto", 0) && !app().dir.empty() && !fe10_setup_automated() && gRolledBack.empty()) check();
    }
    static const char* test = getenv("FE10_UPDATE_AUTO");
    if (test && frame > kConfirmFrames + 60) {
        const Phase p = status().phase;
        if (p == Idle && strstr(test, "check")) check();
        if (p == Available && strstr(test, "install")) install();
        if (p == Ready && strstr(test, "install")) swapAndRestart();
    }
    /* the player waited on the page: install at once; else the page and the title screen offer it */
    if (fe10_mods_menu_open() && gFrame - gPageFrame <= 2 && status().phase == Ready && !gBusy) swapAndRestart();
}

}  // extern "C"
