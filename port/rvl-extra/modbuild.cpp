/* modbuild.cpp: "Generate HD Pack" and the mod folder (docs/port/RELEASE.md). A release holds no
 * mods made from the game; this builds them all (sharp font, button icons, map props, battle
 * models) from the player's own game files with the bundled Python and tools/mods/build_all.py.
 * The mod folder is one folder of the player's, read only, with
 *   - an HD texture pack (Dolphin format): used in place, settings.ini textures.hd_folder is the
 *     folder in it that holds the pack, and / or
 *   - the files of the Blu-ray with the movies: converted to <mods>/hd-movies by the build step
 *     "movies" (tools/mods/hd_movies.py), also in the background while the game runs.
 *
 * Part of the page before the game on the first start (setupui.cpp; the game then starts with the
 * new mods) and a window from the mod menu ("Generate HD Pack", "Set Mod Folder"), where new mods are used
 * after a restart. Settings: mods.folder = the mod folder, mods.movies_folder = the Blu-ray's own
 * folder ("Import HD Movies from Blu-ray" in the mod menu), mods.movies_pending = the folder while the
 * movies are converted in the background (the next start goes on with them).
 *
 * Where the builder is (fe10_modbuilder_dir):
 *   FE10_MODBUILDER  a folder with tools/mods/build_all.py   default: app bundle
 *   FE10_MODBUILDER_PY  its Python                             Contents/Resources/modbuilder/,
 *     AppImage $APPDIR/usr/share/radiant-dawn/modbuilder/, Windows / Linux modbuilder/ next to
 *     fe10_host, else the checkout the program was built in (a parent folder of the program)
 *   with python/ (python-build-standalone or the embeddable Python), glyphs/ (pre-rendered
 *   button glyphs, Kenney Input Prompts, CC0) and, outside macOS, fonts/ (latin.otf, jp.otf).
 *   and ffmpeg/ (tools/ffmpeg/build.sh), which converts the movies.
 * The scripts run without -I: Python's -I drops the script's own folder from sys.path, and
 * the builder scripts import their siblings (the Path of Radiance port lost its battle model
 * poses that way).
 */
#include <imgui.h>

#include "fe10/links.h"
#include "fe10/mods.h"
#include "fe10/disc_image.h"
#include "fe10/setup.h"

#include <algorithm>
#include <atomic>
#include <cctype>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <io.h>
#else
#include <signal.h>
#include <spawn.h>
#include <sys/wait.h>
#include <unistd.h>
extern char** environ;
#endif
#if defined(__APPLE__)
#include <mach-o/dyld.h>
#endif

namespace fs = std::filesystem;

extern "C" {
int fe10_bmgen_running(void);                                  /* modtools.cpp */
const char* fe10_dvd_root(void);                               /* dvd_rvl.cpp, once the game runs */
void fe10_pick_folder_async(const char* prompt);              /* modtools.cpp */
int fe10_pick_folder_poll(char* buf, size_t n);
int fe10_pick_folder_busy(void);
void fe10_restart_game(void);                                  /* savetransfer.cpp */
}
extern std::string gSetupFiles;                                /* setupui.cpp */
void fe10_mods_hd_folder_set(const char* path);                /* mods.cpp */

namespace {

struct Step {
    const char* id;
    const char* title;
    bool want = true;
    int done = 0, total = 0;
    int state = 0;      /* 0 waiting, 1 running, 2 ok, 3 failed, 4 skipped */
    std::string msg;
};
Step gSteps[] = {
    {"font", "Sharp fonts"},
    {"icons", "Controller button icons"},
    {"props", "Other improved 3D models"},
    {"models", "Battle models on the map"},
    {"movies", "HD movies", false},
};

constexpr int kPack = 4;             /* gSteps before the movies: the HD pack */

std::atomic<bool> gOpen{false};
std::atomic<bool> gBackground{false}, gCancelled{false};
bool gPackWant = true;               /* the HD pack is built (always on the first start) */
std::atomic<int> gPhase{0};          /* 0 ask, 1 running, 2 finished */
std::mutex gLock;                    /* gSteps progress, gDiscStep, gLog */
int gDiscDone, gDiscTotal;
std::string gLast;                   /* the builder's last line (log) */
#ifdef _WIN32
std::mutex gJobLock;
HANDLE gJob;                         /* the running builder and its children (gJobLock) */
#else
std::atomic<pid_t> gPid{0};
#endif
std::atomic<bool> gChoosing{false};

#ifdef _WIN32
std::wstring wide(const std::string& s) {
    int k = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), -1, nullptr, 0);
    if (k <= 0) return L"";
    std::wstring w((size_t)k, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.c_str(), -1, &w[0], k);
    w.resize((size_t)k - 1);
    return w;
}
std::wstring exePathW() {
    wchar_t w[4096];
    DWORD n = GetModuleFileNameW(nullptr, w, 4096);
    return n && n < 4096 ? std::wstring(w, n) : L"";
}
#endif

std::string exeDir() {
#if defined(_WIN32)
    if (std::wstring w = exePathW(); !w.empty()) return fs::path(w).parent_path().string();
#elif defined(__APPLE__)
    char p[4096];
    uint32_t n = sizeof p;
    if (_NSGetExecutablePath(p, &n) == 0) return fs::path(p).parent_path().string();
#else
    std::error_code ec;
    auto p = fs::read_symlink("/proc/self/exe", ec);
    if (!ec) return p.parent_path().string();
#endif
    return ".";
}

/* the builder: script, Python, package folder (glyphs, fonts) */
struct Builder {
    std::string script, py, dir;
};
Builder findBuilder() {
    Builder b;
    std::error_code ec;
    std::vector<fs::path> dirs;
    if (const char* s = getenv("FE10_MODBUILDER"); s && *s) dirs.push_back(s);
#if defined(__APPLE__)
    dirs.push_back(fs::path(exeDir()) / ".." / "Resources" / "modbuilder");
#else
    if (const char* a = getenv("APPDIR"); a && *a) dirs.push_back(fs::path(a) / "usr" / "share" / "radiant-dawn" / "modbuilder");
    dirs.push_back(fs::path(exeDir()) / "modbuilder");
#endif
    /* a checkout: the program is build/port-gfx/fe10_host */
    for (fs::path d = fs::path(exeDir()); !d.empty() && d != d.parent_path(); d = d.parent_path()) dirs.push_back(d);
    for (auto& d : dirs)
        if (fs::is_regular_file(d / "tools" / "mods" / "build_all.py", ec)) {
            b.dir = fs::weakly_canonical(d, ec).string();
            b.script = (fs::path(b.dir) / "tools" / "mods" / "build_all.py").string();
            for (const char* rel : {"python/bin/python3", "python/python.exe", "build/venv/bin/python3", "build/venv/Scripts/python.exe"})
                if (fs::exists(fs::path(b.dir) / rel, ec)) {
                    b.py = (fs::path(b.dir) / rel).string();
                    break;
                }
            break;
        }
    if (const char* s = getenv("FE10_MODBUILDER_PY"); s && *s) b.py = s;
#ifdef _WIN32
    if (b.py.empty()) b.py = "python.exe";
#else
    if (b.py.empty()) b.py = "python3";
#endif
    return b;
}

/* ---- versions of the built mods (docs/port/MODS.md) ----
   tools/mods/mod_versions.tsv: what this version's builder makes. A mod whose mod.ini has a lower
   `version` should be built again. Without that line it was built by 0.3.0 or older: version 1, or
   the one whose file (column "since") it has. */
struct Made {
    std::string step, folder, since, note;
    int version;
};
const std::vector<Made>& madeMods() {
    static const std::vector<Made> v = [] {
        std::vector<Made> r;
        std::ifstream f(fs::path(findBuilder().script).parent_path() / "mod_versions.tsv");
        for (std::string l; std::getline(f, l);) {
            if (!l.empty() && l.back() == '\r') l.pop_back();
            if (l.empty() || l[0] == '#') continue;
            std::vector<std::string> c(1);
            for (char ch : l)
                if (ch == '\t') c.emplace_back();
                else c.back() += ch;
            if (c.size() == 6) r.push_back({c[0], c[1], c[4] == "-" ? "" : c[4], c[5] == "-" ? "" : c[5], atoi(c[2].c_str())});
        }
        return r;
    }();
    return v;
}
/* built by this run or the last one, moved in at the next start (dvd_rvl.cpp fe10_mods_install) */
fs::path newMods() { return fs::path(fe10_mods_dir()) / ".new"; }
int builtVersion(const Made& m) {   /* 0 = not built (or a link to a mod the package brings) */
    std::error_code ec;
    fs::path mod = fs::path(fe10_mods_dir()) / m.folder;
    if (fs::path n = newMods() / m.folder; fs::is_regular_file(n / "mod.ini", ec)) mod = n;
    if (!fs::is_directory(mod, ec) || fs::is_symlink(mod, ec)) return 0;
    std::ifstream f(mod / "mod.ini");
    int n;
    for (std::string l; std::getline(f, l);)
        if (sscanf(l.c_str(), " version = %d", &n) == 1) return n;
    /* "2:path": built mods with that file have version 2 */
    if (size_t c = m.since.find(':'); c != std::string::npos && fs::exists(mod / m.since.substr(c + 1), ec)) return atoi(m.since.c_str());
    return 1;
}
bool switchedOn(const Made& m) {
    if (m.step == "models" && !fe10_setting_bool("map.battle_models_on_map", 1)) return false;
    return fe10_mod_enabled(fe10_mods_dir(), m.folder.c_str());
}
/* fresh: suggested before the game, so only mods that are switched on and were not put off */
std::vector<const Made*> outdatedMods(bool fresh) {
    std::vector<const Made*> r;
    if (const char* e = getenv("FE10_MODS_DIR"); e && *e) return r;   /* mods inside an own package, tests */
    for (const Made& m : madeMods()) {
        const int have = builtVersion(m);
        if (!have || have >= m.version) continue;
        if (fresh && (!switchedOn(m) || fe10_setting_int(("mods." + m.folder + ".later").c_str(), 0) >= m.version)) continue;
        r.push_back(&m);
    }
    return r;
}
std::vector<const Made*> gRebuild;   /* what the page / window FE10_WIN_REBUILD offers */
bool rebuilds(const char* step) {
    for (const Made* m : gRebuild)
        if (m->step == step) return true;
    return false;
}

void handleLine(const std::string& l) {
    std::lock_guard<std::mutex> g(gLock);
    gLast = l;
    char id[32] = "";
    int a = 0, b = 0;
    auto step = [&](const char* s) -> Step* {
        for (auto& x : gSteps)
            if (!strcmp(x.id, s)) return &x;
        return nullptr;
    };
    if (sscanf(l.c_str(), "PROGRESS %31s %d %d", id, &a, &b) == 3) {
        if (!strcmp(id, "disc")) gDiscDone = a, gDiscTotal = b;
        else if (Step* s = step(id)) s->done = a, s->total = b;
    } else if (sscanf(l.c_str(), "STEP %31s", id) == 1) {
        if (Step* s = step(id)) s->state = 1;
    } else if (sscanf(l.c_str(), "OK %31s", id) == 1) {
        if (!strcmp(id, "disc")) gDiscDone = gDiscTotal = 1;
        else if (Step* s = step(id)) s->state = 2, s->done = s->total = 1;
    } else if (sscanf(l.c_str(), "FAIL %31s", id) == 1) {
        if (Step* s = step(id)) {
            s->state = 3;
            size_t p = l.find(' ', 5 + strlen(id));
            s->msg = p == std::string::npos ? "" : l.substr(p + 1);
        }
    } else if (sscanf(l.c_str(), "NOTE %31s", id) == 1) {
        size_t p = l.find(' ', 5 + strlen(id));
        if (Step* s = step(id); s && p != std::string::npos) s->msg = l.substr(p + 1);
    }
}

/* the builder's output so far: whole lines to the log and the window */
void takeLines(std::string& buf) {
    size_t nl;
    while ((nl = buf.find('\n')) != std::string::npos) {
        std::string l = buf.substr(0, nl);
        buf.erase(0, nl + 1);
        if (!l.empty() && l.back() == '\r') l.pop_back();
        static int percent = -1;   /* the movies report every few pictures: one log line per percent */
        int d = 0, t = 0;
        const bool movie = sscanf(l.c_str(), "PROGRESS movies %d %d", &d, &t) == 2 && t > 0;
        if (!movie || (int)(100.0 * d / t) != percent) fprintf(stderr, "fe10-modbuild: %s\n", l.c_str());
        if (movie) percent = (int)(100.0 * d / t);
        handleLine(l);
    }
}
/* the builder has ended: steps it did not finish have failed */
void builderEnded() {
    {
        std::lock_guard<std::mutex> g(gLock);
        for (auto& s : gSteps)
            if (s.want && s.state < 2) s.state = 3, s.msg = "stopped";
    }
    if (gBackground.exchange(false) && !gCancelled) {   /* done (or not possible): not again at the next start */
        fe10_setting_set("mods.movies_pending", "");
        fe10_settings_save();
    }
    gPhase = 2;
}
void builderNotStarted(const std::string& py) {
    {
        std::lock_guard<std::mutex> g(gLock);
        for (auto& s : gSteps)
            if (s.want) s.state = 3, s.msg = "the mod builder could not be started (" + py + ")";
    }
    gPhase = 2;
}

#ifdef _WIN32
/* one argument quoted for CommandLineToArgvW / the C runtime */
std::wstring quoted(const std::wstring& a) {
    std::wstring o = L"\"";
    size_t bs = 0;
    for (wchar_t c : a) {
        if (c == L'\\') {
            bs++;
            continue;
        }
        o.append(c == L'"' ? 2 * bs + 1 : bs, L'\\');
        bs = 0;
        o += c;
    }
    o.append(2 * bs, L'\\');
    return o + L"\"";
}

/* a folder this build wrote to; the processes of a cancelled build may need a moment to let go */
void removeTree(const fs::path& p) {
    std::error_code ec;
    for (int k = 0; k < 50; k++) {
        fs::remove_all(p, ec);
        if (!ec) return;
        Sleep(100);
    }
    fprintf(stderr, "fe10-modbuild: %s not removed\n", p.string().c_str());
}

/* starts the builder without a console window, stdout into a pipe, stderr into the log. It runs
   in a job with the scripts it starts: Cancel and the end of the game stop all of them. */
bool spawnBuilder(const std::vector<std::string>& args, HANDLE& out, HANDLE& process) {
    std::wstring cmd;
    for (auto& a : args) cmd += (cmd.empty() ? L"" : L" ") + quoted(wide(a));
    SECURITY_ATTRIBUTES sa = {sizeof sa, nullptr, TRUE};
    HANDLE rd = nullptr, wr = nullptr, err = nullptr;
    if (!CreatePipe(&rd, &wr, &sa, 0)) return false;
    SetHandleInformation(rd, HANDLE_FLAG_INHERIT, 0);
    HANDLE nul = CreateFileW(L"NUL", GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, &sa,
                             OPEN_EXISTING, 0, nullptr);
    int fd = _fileno(stderr);
    HANDLE log = fd >= 0 ? (HANDLE)_get_osfhandle(fd) : INVALID_HANDLE_VALUE;
    if (log == INVALID_HANDLE_VALUE || log == (HANDLE)-2 ||
        !DuplicateHandle(GetCurrentProcess(), log, GetCurrentProcess(), &err, 0, TRUE, DUPLICATE_SAME_ACCESS))
        err = nullptr;
    HANDLE job = CreateJobObjectW(nullptr, nullptr);
    JOBOBJECT_EXTENDED_LIMIT_INFORMATION li = {};
    li.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
    if (job) SetInformationJobObject(job, JobObjectExtendedLimitInformation, &li, sizeof li);

    /* only these handles go to the child (not the game's files) */
    HANDLE inherit[3] = {wr, nul, err};
    SIZE_T n = 0;
    InitializeProcThreadAttributeList(nullptr, 1, 0, &n);
    std::vector<char> mem(n);
    auto* al = (LPPROC_THREAD_ATTRIBUTE_LIST)mem.data();
    STARTUPINFOEXW si = {};
    si.StartupInfo.cb = sizeof si;
    si.StartupInfo.dwFlags = STARTF_USESTDHANDLES;
    si.StartupInfo.hStdInput = nul;
    si.StartupInfo.hStdOutput = wr;
    si.StartupInfo.hStdError = err ? err : nul;
    PROCESS_INFORMATION pi = {};
    bool ok = false;
    if (job && nul != INVALID_HANDLE_VALUE && InitializeProcThreadAttributeList(al, 1, 0, &n)) {
        si.lpAttributeList = al;
        ok = UpdateProcThreadAttribute(al, 0, PROC_THREAD_ATTRIBUTE_HANDLE_LIST, inherit,
                                       (err ? 3 : 2) * sizeof(HANDLE), nullptr, nullptr) &&
             CreateProcessW(nullptr, &cmd[0], nullptr, nullptr, TRUE,
                            CREATE_NO_WINDOW | CREATE_SUSPENDED | EXTENDED_STARTUPINFO_PRESENT, nullptr, nullptr,
                            &si.StartupInfo, &pi);
        DeleteProcThreadAttributeList(al);
    }
    if (ok && !AssignProcessToJobObject(job, pi.hProcess)) {
        TerminateProcess(pi.hProcess, 1);
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
        ok = false;
    }
    if (!ok) fprintf(stderr, "fe10-modbuild: cannot start %s (error %lu)\n", args[0].c_str(), GetLastError());
    CloseHandle(wr);
    if (nul != INVALID_HANDLE_VALUE) CloseHandle(nul);
    if (err) CloseHandle(err);
    if (!ok) {
        CloseHandle(rd);
        if (job) CloseHandle(job);
        return false;
    }
    {
        std::lock_guard<std::mutex> g(gJobLock);
        gJob = job;
    }
    ResumeThread(pi.hThread);
    CloseHandle(pi.hThread);
    out = rd;
    process = pi.hProcess;
    return true;
}

void cancelBuilder() {
    gCancelled = true;
    std::lock_guard<std::mutex> g(gJobLock);
    if (gJob) TerminateJobObject(gJob, 1);
}

void runBuilder(std::vector<std::string> args) {
    /* the disc files of a build (1.3 GB): a fixed folder, so that a stopped build (Cancel, the
       game closed) leaves nothing behind for good */
    fs::path user = fe10_user_dir(), work = user / "modbuild-work";
    removeTree(work);
    args.insert(args.end(), {"--work", work.string()});
    HANDLE out, process;
    if (!spawnBuilder(args, out, process)) {
        builderNotStarted(args[0]);
        return;
    }
    std::string buf;
    char tmp[4096];
    DWORD n;
    while (ReadFile(out, tmp, sizeof tmp, &n, nullptr) && n) {
        buf.append(tmp, n);
        takeLines(buf);
    }
    CloseHandle(out);
    WaitForSingleObject(process, INFINITE);
    CloseHandle(process);
    {
        std::lock_guard<std::mutex> g(gJobLock);
        CloseHandle(gJob);
        gJob = nullptr;
    }
    removeTree(work);
    removeTree(fs::path(fe10_mods_dir()) / ".building");
    removeTree(newMods() / ".building");
    /* after a failure it stays until the next build: the logs of the workers are in it */
    if (gCancelled) removeTree(newMods() / ".battle-models.building");
    builderEnded();
}
#else
void cancelBuilder() {
    gCancelled = true;
    if (gPid.load() > 0) kill(gPid.load(), SIGTERM);
}

void runBuilder(std::vector<std::string> args) {
    std::vector<char*> av;
    for (auto& s : args) av.push_back(const_cast<char*>(s.c_str()));
    av.push_back(nullptr);
    int pfd[2];
    if (pipe(pfd) != 0) {
        handleLine("FAIL disc cannot start the builder");
        gPhase = 2;
        return;
    }
    posix_spawn_file_actions_t fa;
    posix_spawn_file_actions_init(&fa);
    posix_spawn_file_actions_adddup2(&fa, pfd[1], 1);
    posix_spawn_file_actions_addclose(&fa, pfd[0]);
    pid_t pid = 0;
    int rc = posix_spawnp(&pid, av[0], &fa, nullptr, av.data(), environ);
    posix_spawn_file_actions_destroy(&fa);
    close(pfd[1]);
    if (rc != 0) {
        close(pfd[0]);
        builderNotStarted(args[0]);
        return;
    }
    gPid = pid;
    std::string buf;
    char tmp[4096];
    ssize_t n;
    while ((n = read(pfd[0], tmp, sizeof tmp)) > 0) {
        buf.append(tmp, (size_t)n);
        takeLines(buf);
    }
    close(pfd[0]);
    int st = 0;
    waitpid(pid, &st, 0);
    gPid = 0;
    builderEnded();
}
#endif

/* Playing from a disc image: the scripts read files, so the folders this build needs are unpacked
   to <user dir>/modbuild-disc and removed after it (0.05 to 2 GB, a few seconds) */
fs::path discDir() { return fs::path(fe10_user_dir()) / "modbuild-disc"; }
void removeDiscDir() {
    /* the build thread and fe10_modbuild_stop() come here at the same time when the window is closed;
       remove_all ends early, without an error, when something it listed is gone already */
    static std::mutex lock;
    std::lock_guard<std::mutex> g(lock);
    std::error_code ec;
    for (int k = 0; k < 50; k++) {   /* Windows: a cancelled script may need a moment to let go */
        fs::remove_all(discDir(), ec);
        if (!ec) return;
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    fprintf(stderr, "fe10-modbuild: %s not removed\n", discDir().string().c_str());
}
std::atomic<bool> gDiscUsed;   /* this session wrote it */
void runFromImage(std::vector<std::string> args, std::string image, std::vector<std::string> what) {
    gDiscUsed = true;
    removeDiscDir();
    fprintf(stderr, "fe10-modbuild: unpacking what the build needs from the disc image\n");
    const std::string err = fe10_disc_unpack(image, discDir().string(), what, nullptr, [] { return gCancelled.load(); });
    if (!err.empty() || gCancelled) {
        removeDiscDir();
        {
            std::lock_guard<std::mutex> g(gLock);
            for (auto& s : gSteps)
                if (s.want) s.state = 3, s.msg = gCancelled ? "stopped" : err;
        }
        builderEnded();
        return;
    }
    runBuilder(args);
    removeDiscDir();
}

int gWin = FE10_WIN_ALL;  /* what the window (or the first-start page: ALL) offers */
std::string gMoviesFrom;  /* the folder the movies are converted from */
std::string modFolder() {
    if (gWin == FE10_WIN_MOVIES)
        if (const char* m = fe10_setting("mods.movies_folder", ""); m && *m) return m;
    const char* f = fe10_setting("mods.folder", "");
    if (!f || !*f) f = fe10_setting("textures.hd_folder", "");   /* chosen before there was a mod folder */
    return f ? f : "";
}

void start() {
    Builder b = findBuilder();
    std::string only;
    for (auto& s : gSteps) {
        s.state = s.want ? 0 : 4;
        s.done = s.total = 0;
        s.msg.clear();
        if (s.want) only += (only.empty() ? "" : ",") + std::string(s.id);
    }
    if (only.empty()) return;
    gDiscDone = gDiscTotal = 0;
    gCancelled = false;
    /* -B: no .pyc files written into the (signed, maybe read-only) app package */
    /* the first-start pages know the folder before the game set its root; the menu later uses
       the game's (made absolute: the builder runs in its own folder) */
    std::string files = gSetupFiles;
    if (files.empty())
        if (const char* r = fe10_dvd_root(); r && *r) files = fs::absolute(r).string();
    std::error_code fec;
    const bool image = fs::is_regular_file(files, fec);
    const std::string disc = files;
    std::vector<std::string> what = {"Fonts", "window"};   /* build_all.py looks for these two */
    if (image) {
        files = discDir().string();
        for (auto& s : gSteps) {
            if (!s.want) continue;
            if (!strcmp(s.id, "props")) what.insert(what.end(), {"zmap", "zbg"});
            if (!strcmp(s.id, "models")) what.insert(what.end(), {"ymu", "zu", "FE10Anim.cms", "FE10Battle.cms", "FE10Data.cms"});
            if (!strcmp(s.id, "movies")) what.push_back("Movie");
        }
    }
    std::vector<std::string> a = {b.py, "-B", "-E", "-s", "-X", "utf8", b.script, "--files", files, "--mods",
                                  fe10_mods_dir(), "--new", newMods().string(), "--only", only};
    if (!b.dir.empty()) {
        std::error_code ec;
        fs::path g = fs::path(b.dir) / "glyphs";
        if (fs::is_directory(g, ec)) a.insert(a.end(), {"--glyphs", g.string()});
        fs::path f = fs::path(b.dir) / "fonts";
        if (fs::is_regular_file(f / "latin.otf", ec)) a.insert(a.end(), {"--latin", (f / "latin.otf").string()});
        if (fs::is_regular_file(f / "jp.otf", ec)) a.insert(a.end(), {"--jp", (f / "jp.otf").string()});
    }
    if (gSteps[kPack].want) a.insert(a.end(), {"--movies", gMoviesFrom});
    if (const char* f = getenv("FE10_FFMPEG"); f && *f) a.insert(a.end(), {"--ffmpeg", f});
    if (const char* hd = fe10_setting("textures.hd_folder", ""); hd && *hd) a.insert(a.end(), {"--hd", hd});
    if (const char* g = getenv("FE10_MODBUILDER_GLYPHS"); g && *g) a.insert(a.end(), {"--glyphs", g});
    gPhase = 1;
    if (image) std::thread(runFromImage, a, disc, what).detach();
    else std::thread(runBuilder, a).detach();
}

/* ---- the mod folder: what is in it (looked at on a worker thread) ---- */
struct Found {
    std::string dir;        /* the folder looked at */
    std::string textures;   /* the folder to use as HD texture pack, "" = none */
    std::string videos;     /* the first video file or Blu-ray image, "" = none */
};
Found gFound;               /* under gLock */
std::atomic<bool> gLooking{false};

std::string lowerExt(const fs::path& p) {
    std::string e = p.extension().string();
    for (char& c : e) c = (char)tolower((unsigned char)c);
    return e;
}
bool isTexture(const fs::path& p) {
    const std::string e = lowerExt(p);
    return (e == ".png" || e == ".dds") && p.filename().native().compare(0, 5, fs::path("tex1_").native()) == 0;
}
bool contains(const fs::path& p, long long from, size_t n, const char* what) {   /* from < 0: from the end */
    FILE* f = fopen(p.string().c_str(), "rb");
    if (!f) return false;
    std::string b(n, '\0');
    std::error_code ec;
    const long long size = (long long)fs::file_size(p, ec);
    if (from < 0) from = size > -from ? size + from : 0;
    if (from > 1 << 30)   /* near the end of a large file: long is 32 bits on Windows */
#ifdef _WIN32
        _fseeki64(f, from, SEEK_SET);
#else
        fseeko(f, from, SEEK_SET);
#endif
    else fseek(f, (long)from, SEEK_SET);
    b.resize(fread(&b[0], 1, n, f));
    fclose(f);
    return b.find(what) != std::string::npos;
}
/* could this file hold the movies? hd_movies.py looks closer */
bool isVideo(const fs::directory_entry& e) {
    const std::string x = lowerExt(e.path());
    std::error_code ec;
    if (x != ".m2ts" && x != ".mts" && x != ".m2t" && x != ".ts" && x != ".mkv" && x != ".mp4" && x != ".m4v" &&
        x != ".mov" && x != ".iso" && x != ".img" && x != ".udf" && x != ".zip")
        return false;
    if (e.file_size(ec) < 4u << 20 || ec) return false;
    if (x == ".iso" || x == ".img" || x == ".udf") return contains(e.path(), 32768, 65536, "NSR0");   /* UDF: not a game disc */
    if (x == ".zip") return contains(e.path(), -(1 << 18), 1 << 18, ".m2ts") || contains(e.path(), -(1 << 18), 1 << 18, ".iso");
    return true;
}
/* the pack's own folder: down from `dir` while everything is in one subfolder (a pack may be a
   mod with textures/ and mod.ini, whose folder has to be given as it is) */
fs::path packRoot(fs::path dir, const std::vector<fs::path>& textures) {
    for (int k = 0; k < 16; k++) {
        std::error_code ec;
        if (fs::is_directory(dir / "textures", ec) || fs::is_regular_file(dir / "mod.ini", ec)) return dir;
        fs::path sub;
        for (auto& t : textures) {
            fs::path r = t.lexically_relative(dir);
            if (r.empty() || r.begin() == r.end()) return dir;
            fs::path first = *r.begin();
            if (first == ".") return dir;                   /* textures right in this folder */
            if (!sub.empty() && first != sub) return dir;   /* in several subfolders */
            sub = first;
        }
        static const char* const cats[] = {"portraits", "illustrations", "fonts", "other", "icons", "labels"};
        for (const char* c : cats)
            if (sub == c) return dir;                       /* a mod's textures/ folder with one category */
        if (sub.empty()) return dir;
        dir /= sub;
    }
    return dir;
}
/* the port's own small mods (tools/mods), e.g. in the mods folder of another installation: they have
   textures too, but are no HD texture pack */
bool ownMod(const fs::path& p) {
    std::string n = p.filename().string();
    for (char& c : n) c = (char)tolower((unsigned char)c);
    std::error_code ec;
    return n == "button-icons" || n == "sharp-font" ||
           (fs::is_regular_file(p / "mapping.tsv", ec) && fs::is_directory(p / "Xbox", ec));   /* button-icons, renamed */
}
Found look(const std::string& dir) {
    Found f;
    f.dir = dir;
    std::vector<fs::path> tex;    /* folders with textures */
    std::error_code ec;
    int n = 0;
    /* also one of its variants: button-icons/Xbox, or the textures folder in there */
    fs::path up = fs::path(dir);
    if (!up.has_filename()) up = up.parent_path();
    bool own = false;
    for (int k = 0; k < 3 && !up.empty(); k++, up = up.parent_path()) own |= ownMod(up);
    LinkGuard links;
    for (auto it = fs::recursive_directory_iterator(dir, fs::directory_options::skip_permission_denied |
                                                             fs::directory_options::follow_directory_symlink, ec);
         !ec && it != fs::recursive_directory_iterator() && n < 500000; it.increment(ec), n++) {
        std::error_code e2;
        if (it.depth() > 12) it.disable_recursion_pending();
        if (links.skip(*it) || (it->is_directory(e2) && ownMod(it->path()))) {
            it.disable_recursion_pending();
            continue;
        }
        if (!it->is_regular_file(e2)) continue;
        if (isTexture(it->path())) {
            if (own) continue;
            fs::path d = it->path().parent_path();
            if (tex.empty() || tex.back() != d) tex.push_back(d);
        } else if (f.videos.empty() && isVideo(*it)) {
            f.videos = it->path().lexically_relative(dir).string();
        }
    }
    if (!tex.empty()) f.textures = packRoot(dir, tex).string();
    return f;
}
void lookAgain() {
    const std::string dir = modFolder();
    if (dir.empty() || gLooking.exchange(true)) return;
    std::thread([dir] {
        Found f = look(dir);
        {
            std::lock_guard<std::mutex> g(gLock);
            gFound = f;
        }
        gLooking = false;
    }).detach();
}

void setFolder(const std::string& dir) {
    fe10_setting_set(gWin == FE10_WIN_MOVIES ? "mods.movies_folder" : "mods.folder", dir.c_str());
    if (dir.empty() && gWin != FE10_WIN_MOVIES) fe10_mods_hd_folder_set("");
    fe10_settings_save();
    lookAgain();
}
/* main / game thread: a folder the chooser returned */
void takeChosen() {
    if (!gChoosing.load()) return;
    char buf[4096] = "";
    if (const char* t = getenv("FE10_SETUP_PICK_MODS"); t && *t) snprintf(buf, sizeof buf, "%s", t);   /* tests */
    else if (!fe10_pick_folder_poll(buf, sizeof buf)) return;
    gChoosing = false;
    if (*buf) setFolder(buf);
}
Found found() {
    std::lock_guard<std::mutex> g(gLock);
    return gFound.dir == modFolder() ? gFound : Found();
}

/* what Start would build includes the battle models, which "Generate Battle Models" is making right now */
bool modelsBusy() {
    const bool pack = gPackWant && (gWin == FE10_WIN_ALL || gWin == FE10_WIN_PACK || (gWin == FE10_WIN_REBUILD && rebuilds("models")));
    return pack && fe10_bmgen_running();
}

/* the window in the game. true = close it */
bool drawWindow() {
    const int st = fe10_modbuild_state();
    bool leave = false;
    if (st == FE10_BUILD_IDLE) {
        fe10ui::beginPanel(gWin == FE10_WIN_MOVIES ? "Import HD Movies from Blu-ray" : gWin == FE10_WIN_PACK ? "Generate HD Pack"
                          : gWin == FE10_WIN_REBUILD ? "Rebuild Your Mods?" : "Set Mod Folder", false);
        fe10_modbuild_options();
        const bool busy = modelsBusy();
        if (busy) fe10ui::hint("The battle models are being generated. Wait until that is done.");
        fe10ui::beginFooter();
        ImGui::BeginDisabled(!fe10_modbuild_wanted() || gChoosing.load() || busy);
        if (fe10ui::footerButton("Start", fe10ui::Primary) || (!busy && fe10ui::autoPress("start")))
            leave = !fe10_modbuild_start();   /* nothing to convert: the folder is set */
        ImGui::EndDisabled();
        if (fe10ui::footerButton("Close", fe10ui::Secondary)) leave = true;
        fe10ui::endPanel();
        return leave;
    }
    bool newPack = false;
    {
        std::lock_guard<std::mutex> g(gLock);
        for (int i = 0; i < kPack; i++) newPack |= gSteps[i].state == 2;
    }
    const bool running = st == FE10_BUILD_RUNNING || st == FE10_BUILD_MOVIES;
    fe10ui::beginPanel(running ? "Working..." : st == FE10_BUILD_OK ? "Ready" : "Not everything worked", false);
    fe10ui::text(st == FE10_BUILD_RUNNING  ? "This takes a while. The game waits."
                 : st == FE10_BUILD_MOVIES ? "You can go on playing: each movie is used as soon as it is done."
                 : newPack && gWin == FE10_WIN_REBUILD ? "The new mods are used after a restart of the game."
                 : newPack                 ? "The new HD pack is used after a restart of the game."
                 : st == FE10_BUILD_OK     ? "The movies are used from now on."
                                           : "You can try again here.");
    fe10ui::gap(8);
    fe10_modbuild_rows();
    fe10ui::beginFooter();
    if (running) {
        if (st == FE10_BUILD_MOVIES && fe10ui::footerButton("Play On", fe10ui::Primary)) {
            fe10_modbuild_background();
            leave = true;
        }
        if (fe10ui::footerButton("Cancel", fe10ui::Secondary) || fe10ui::autoPress("cancel")) fe10_modbuild_cancel();
    } else {
        if (newPack && (fe10ui::footerButton("Restart Now", fe10ui::Primary) || fe10ui::autoPress("again"))) fe10_restart_game();
        if (fe10ui::footerButton(newPack ? "Later" : "Close", fe10ui::Secondary)) leave = true;
    }
    fe10ui::endPanel();
    if (leave) fe10_modbuild_done();
    return leave;
}

}  // namespace

void fe10_modbuild_options(void) {
    takeChosen();
    static int frames;            /* files may be put into the folder while the page is shown */
    if (frames++ % 180 == 0) lookAgain();
    if (gWin == FE10_WIN_REBUILD) {
        fe10ui::text("This version of the game makes a better version of:");
        fe10ui::gap(6);
        for (const Made* m : gRebuild) {
            for (const Step& s : gSteps)
                if (m->step == s.id) fe10ui::heading(s.title);
            if (!m->note.empty()) fe10ui::hint(m->note.c_str());
            fe10ui::gap(4);
        }
        fe10ui::text("They are made from your own game again. What you have now keeps working until then.");
        fe10ui::hint("This can take up to 5 minutes on slower computers.");
        fe10ui::hint("You can also do it later: mod menu, page Mods.");
        return;
    }
    if (gWin == FE10_WIN_MOVIES) {
        fe10ui::text("Choose the folder with your Blu-ray \"Fire Emblem HD Movie Collection\".");
        fe10ui::hint("ISO, BDMV folder, M2TS, MKV, MP4 or ZIP, without copy protection.");
        fe10ui::hint("Runs in the background while you play. Needs about 900 MB of disk space.");
        fe10ui::gap(6);
    } else {
        if (fe10ui::autoPress("nopack")) gPackWant = false;   /* tests */
        if (gWin == FE10_WIN_PACK) {
            fe10ui::text("Battle models on the map: see every unit in full battle detail!");
            fe10ui::hint("Plus sharp fonts, button icons and other improved 3D models.");
            fe10ui::hint("Done only once. This can take up to 5 minutes on slower computers and needs 300 to 500 MB of disk space.");
            fe10ui::hint("Want to play the original? You can turn it off in the mod menu at any time.");
            return;
        }
        if (gWin == FE10_WIN_ALL) {
            fe10ui::gap(6);
            fe10ui::heading("Mod folder (optional)");
        }
        fe10ui::text("In this folder you can put your mods, for example:");
        fe10ui::hint("- HD texture pack: used right from this folder, no extra disk space.");
        fe10ui::hint("- Your Fire Emblem HD Movie Collection Blu-ray (ISO, BDMV folder, M2TS, MKV, MP4 or ZIP, without copy "
                     "protection): the game's movies are cut out and converted. Needs about 900 MB of extra disk space.");
    }
    const std::string dir = modFolder();
    const Found f = found();
    const bool fits = !f.videos.empty() || (gWin != FE10_WIN_MOVIES && !f.textures.empty());
    ImGui::BeginDisabled(gChoosing.load());
    if (fe10ui::button(fits ? "Folder found###modfolder" : !dir.empty() ? "Change Folder...###modfolder"
                       : gWin == FE10_WIN_MOVIES ? "Choose Folder...###modfolder" : "Choose Mod Folder...###modfolder",
                       fits ? fe10ui::Found : fe10ui::Blue) || fe10ui::autoPress("mods"))
        if (!gChoosing.exchange(true) && !getenv("FE10_SETUP_PICK_MODS"))
            fe10_pick_folder_async(gWin == FE10_WIN_MOVIES ? "Choose the folder with your Blu-ray files"
                                               : "Choose the folder with your HD texture pack or your Blu-ray files");
    ImGui::EndDisabled();
    if (dir.empty()) return;
    if (gWin != FE10_WIN_MOVIES) {
        ImGui::SameLine();
        if (fe10ui::button("Remove", fe10ui::Secondary) || fe10ui::autoPress("remove")) {
            setFolder("");
            return;
        }
    }
    fe10ui::path(dir.c_str());
    if (f.dir.empty()) fe10ui::hint("Looking into the folder...");
    else if (gWin == FE10_WIN_MOVIES) fe10ui::hint(f.videos.empty() ? "No videos in it yet." : ("Found: " + f.videos).c_str());
    else if (f.textures.empty() && f.videos.empty()) fe10ui::hint("Nothing for the game in it yet.");
    else
        fe10ui::hint(("Found: " + std::string(f.textures.empty() ? "" : "HD textures") +
                      (f.textures.empty() || f.videos.empty() ? "" : ", ") + (f.videos.empty() ? "" : "videos (" + f.videos + ")"))
                         .c_str());
}
bool fe10_modbuild_wanted(void) {
    if (gWin == FE10_WIN_MOVIES) return !found().videos.empty();
    if (gWin == FE10_WIN_REBUILD) return !gRebuild.empty();
    return (gPackWant && gWin != FE10_WIN_FOLDER) || (!modFolder().empty() && gWin != FE10_WIN_PACK);
}
bool fe10_modbuild_start(void) {
    if (modelsBusy()) return false;
    const std::string dir = modFolder();
    bool movies = false;
    if (!dir.empty() && gWin != FE10_WIN_PACK && gWin != FE10_WIN_REBUILD) {
        Found f = found();
        if (f.dir.empty()) f = look(dir);   /* Start was pressed before the first look was over */
        if (gWin != FE10_WIN_MOVIES && f.textures != fe10_setting("textures.hd_folder", "")) fe10_mods_hd_folder_set(f.textures.c_str());
        movies = !f.videos.empty();
        fprintf(stderr, "fe10-modbuild: mod folder %s: textures %s, videos %s\n", dir.c_str(),
                f.textures.empty() ? "-" : f.textures.c_str(), movies ? f.videos.c_str() : "-");
    }
    const bool pack = gPackWant && (gWin == FE10_WIN_ALL || gWin == FE10_WIN_PACK || gWin == FE10_WIN_REBUILD);
    for (int i = 0; i < kPack; i++) gSteps[i].want = pack && (gWin != FE10_WIN_REBUILD || rebuilds(gSteps[i].id));
    gSteps[kPack].want = movies;
    gMoviesFrom = dir;
    if (!pack && !movies) return false;
    if (movies && !fe10_modbuild_movies()) {   /* the first import: with the Blu-ray's sound */
        fe10_setting_set("textures.movie_sound", "video");
        fe10_settings_save();
    }
    start();
    return true;
}
int fe10_modbuild_state(void) {
    const int phase = gPhase.load();
    if (phase == 0) return FE10_BUILD_IDLE;
    std::lock_guard<std::mutex> g(gLock);
    bool pack = true, ok = true;
    for (int i = 0; i <= kPack; i++) {
        const Step& s = gSteps[i];
        if (s.state == 4) continue;
        ok &= s.state == 2;
        if (i < kPack) pack &= s.state >= 2;
    }
    if (phase == 2) return ok ? FE10_BUILD_OK : FE10_BUILD_FAILED;
    return pack && gSteps[kPack].want ? FE10_BUILD_MOVIES : FE10_BUILD_RUNNING;
}
int fe10_modbuild_models(void) {
    if (gPhase.load() != 1) return 0;
    std::lock_guard<std::mutex> g(gLock);
    for (const Step& s : gSteps)
        if (!strcmp(s.id, "models")) return s.want && s.state < 2;
    return 0;
}
void fe10_modbuild_rows(void) {
    const bool movies = !found().videos.empty();
    std::lock_guard<std::mutex> g(gLock);
    /* a bar for each part, from its own progress: parts may be built at the same time */
    const bool idle = gPhase.load() == 0;   /* Start was pressed, the disc is still checked: what will be built */
    static const char* const order[] = {"models", "font", "icons", "props", "movies"};
    std::string said;   /* one reason for all of them (the mods folder cannot be used) is shown once */
    for (const char* id : order)
        for (const Step& p : gSteps) {
            if (strcmp(p.id, id)) continue;
            if (idle && (!strcmp(id, "movies") ? movies : gPackWant)) fe10ui::progress(p.title, 0.f, "Waiting", false), fe10ui::gap(4);
            if (idle || p.state == 4) continue;
            const float f = p.state == 2 ? 1.f : p.total > 0 ? (float)p.done / (float)p.total : 0.f;
            char s[32];
            snprintf(s, sizeof s, "%d%%", (int)(f * 100));
            fe10ui::progress(p.title, f, p.state == 2 ? "Done" : p.state == 3 ? "Not complete" : p.state == 1 ? s : "Waiting", p.state == 3);
            if (p.state == 3) {
                if (p.msg.empty() || p.msg != said) fe10ui::error(p.msg.empty() ? "failed" : p.msg.c_str());
                said = p.msg;
            }
            else if (p.state == 1 && !p.msg.empty()) fe10ui::hint(p.msg.c_str());
            fe10ui::gap(4);
        }
}
void fe10_modbuild_cancel(void) { cancelBuilder(); }
void fe10_modbuild_done(void) {
    if (gPhase.load() == 2) gPhase = 0;
}
void fe10_modbuild_background(void) {
    gBackground = true;
    fe10_setting_set("mods.movies_pending", gMoviesFrom.c_str());
    if (gPhase.load() == 2) {   /* it has just ended */
        gBackground = false;
        fe10_setting_set("mods.movies_pending", "");
    }
    fe10_settings_save();
}
/* disc files left by a build that was killed (this one's, "Generate Battle Models"'); a day old: a
   build started by an earlier session may still read them */
void fe10_modbuild_cleanup(void) {
    std::error_code ec;
    for (const fs::path& p : {discDir(), fs::path(fe10_user_dir()) / "battle-models-disc"}) {
        const auto t = fs::last_write_time(p, ec);
        if (ec || fs::file_time_type::clock::now() - t < std::chrono::hours(24)) continue;
        fs::remove_all(p, ec);
    }
}
void fe10_modbuild_pack_off(void) { gPackWant = false; }
void fe10_modbuild_resume(void) {
    if (const char* p = fe10_setting("mods.movies_pending", ""); !p || !*p) return;
    else gMoviesFrom = p;
    for (int i = 0; i < kPack; i++) gSteps[i].want = false;
    gSteps[kPack].want = true;
    fprintf(stderr, "fe10-modbuild: going on with the movies\n");
    gBackground = true;
    start();
}
void fe10_modbuild_stop(void) {
    if (gPhase.load() == 1) cancelBuilder();
    for (int k = 0; k < 100 && gPhase.load() == 1; k++) std::this_thread::sleep_for(std::chrono::milliseconds(50));
    if (gDiscUsed) removeDiscDir();   /* the program ends now, maybe before the build thread gets to it */
}
std::string fe10_modbuilder_dir(void) { return findBuilder().dir; }
std::string fe10_modbuilder_python(void) { return findBuilder().py; }

/* game thread, inside an ImGui frame (mods.cpp fe10_mods_frame) */
void fe10_modbuild_frame(void) {
    if (!gOpen.load()) return;
    fe10ui::Look look;
    if (drawWindow()) gOpen = false;
}
int fe10_modbuild_movies(void) {
    int n = 0;
    std::error_code ec;
    for (const char* m : {"gop_no_g", "s1", "s3", "s4", "s6", "s6_2", "s7", "s8", "s9", "gop"})
        n += fs::is_regular_file(fs::path(fe10_mods_dir()) / "hd-movies" / "videos" / (std::string(m) + ".webm"), ec);
    return n;
}
int fe10_modbuild_open(void) { return gOpen.load(); }
bool fe10_modbuild_choosing(void) { return gChoosing.load(); }
bool fe10_modbuild_outdated(void) {
    std::vector<const Made*> v = outdatedMods(true);
    if (v.empty()) return false;
    gRebuild = std::move(v);
    gWin = FE10_WIN_REBUILD;
    gPackWant = true;
    return true;
}
void fe10_modbuild_later(void) {
    for (const Made* m : gRebuild)
        if (builtVersion(*m) < m->version) fe10_setting_set_int(("mods." + m->folder + ".later").c_str(), m->version);
    fe10_settings_save();
}
/* game thread; the menu asks every frame, the files are looked at now and then */
std::string fe10_modbuild_rebuild(std::string* what) {
    static std::string label, names;
    static int age;
    if (age-- <= 0) {
        age = 120;
        label.clear(), names.clear();
        const std::vector<const Made*> v = outdatedMods(false);
        for (const Made* m : v)
            for (const Step& s : gSteps)
                if (m->step == s.id) label = s.title, names += (names.empty() ? "" : ", ") + label;
        if (!v.empty()) label = v.size() == 1 ? "Rebuild " + label : "Rebuild " + std::to_string(v.size()) + " Mods";
    }
    if (what) *what = names;
    return label;
}
bool fe10_modbuild_have_pack(void) {
    std::error_code ec;
    for (const char* m : {"sharp-font", "button-icons", "refined-props", "battle-models"})
        if (!fs::is_directory(fs::path(fe10_mods_dir()) / m, ec) && !fs::is_directory(newMods() / m, ec)) return false;
    return true;
}
void fe10_modbuild_show(int win) {
    fe10_modbuild_done();
    if (gPhase.load() == 0) {
        gWin = win;
        gPackWant = win == FE10_WIN_PACK || win == FE10_WIN_REBUILD;
        if (win == FE10_WIN_REBUILD) gRebuild = outdatedMods(false);
        lookAgain();
    }
    gOpen = true;
}
