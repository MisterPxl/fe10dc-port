/* modtools.cpp: mod menu entries that start other programs (docs/port/MOD_MENU.md).

   fe10_pick_folder_async(prompt): the system's folder dialog on a worker thread ("Load HD
     Textures", Textures page). macOS: osascript "choose folder"; Windows: winfolder.h;
     Linux: the desktop portal (fe10/filedialog.h) where the build has it, else zenity.
     fe10_pick_folder_poll() returns 1 once when the dialog was closed (path "" = cancelled).

   fe10_bmgen_start(): "Generate / Regenerate Battle Models" (Mods page). Runs
     tools/mods/build_battle_models.py from the port's source folder with Python 3 in the
     background: it writes <mods>/battle-models (the approved final state, all models) and
     reports its progress in <user dir>/battle_models_status.txt; the output of the run goes to
     <user dir>/battle_models.log. The game keeps running; the new models are used after a
     restart. Source folder: $FE10_SOURCE_DIR, settings.ini [mods] source_dir, the folder the
     game was built from (compile definition FE10_SOURCE_DIR), else a parent folder of the
     executable that holds tools/mods. Python: $FE10_MODS_PYTHON, the source's build/venv, else
     python3 on the usual paths (Windows: py -3 / python).

   Only libSystem / Win32 calls (the host link stubs unknown external names; no realpath()). */
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include "winfolder.h"
#include <direct.h>
#else
#include <fcntl.h>
#include <signal.h>
#include <spawn.h>
#include <sys/wait.h>
#include <unistd.h>
#endif
#if defined(__APPLE__)
#include <mach-o/dyld.h>
#endif

#include <atomic>
#include <chrono>
#include <filesystem>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#include "fe10/disc_image.h"
#include "fe10/mods.h"
#include "fe10/setup.h"
#if defined(__linux__) && __has_include("fe10/filedialog.h")
#include "fe10/filedialog.h"
#define FE10_HAVE_PORTAL 1
#endif

#ifndef _WIN32
extern char** environ;
#endif
extern "C" const char* fe10_dvd_root(void);   /* dvd_rvl.cpp */

namespace {

bool exists(const std::string& p) {
    struct stat st;
    return !p.empty() && stat(p.c_str(), &st) == 0;
}
bool isAbs(const std::string& p) {
#ifdef _WIN32
    return p.size() > 2 && (p[1] == ':' || (p[0] == '\\' && p[1] == '\\'));
#else
    return !p.empty() && p[0] == '/';
#endif
}
std::string absPath(const std::string& p) {
    if (p.empty() || isAbs(p)) return p;
    char cwd[4096] = "";
#ifdef _WIN32
    if (!_getcwd(cwd, sizeof cwd)) return p;
    return std::string(cwd) + "\\" + p;
#else
    if (!getcwd(cwd, sizeof cwd)) return p;
    return std::string(cwd) + "/" + p;
#endif
}
std::string parent(const std::string& p) {
    size_t s = p.find_last_of("/\\");
    return s == std::string::npos || s == 0 ? std::string() : p.substr(0, s);
}

/* ---------------------------------------------------------------- running a program */
#ifdef _WIN32
std::string quoteArg(const std::string& a) {
    if (!a.empty() && a.find_first_of(" \t\n\v\"") == std::string::npos) return a;
    std::string o = "\"";
    for (size_t i = 0; i < a.size(); i++) {
        size_t bs = 0;
        while (i < a.size() && a[i] == '\\') { bs++; i++; }
        if (i == a.size()) o.append(bs * 2, '\\');
        else if (a[i] == '"') { o.append(bs * 2 + 1, '\\'); o.push_back('"'); }
        else { o.append(bs, '\\'); o.push_back(a[i]); }
    }
    o.push_back('"');
    return o;
}
std::string cmdLine(const std::vector<std::string>& args) {
    std::string cmd;
    for (size_t i = 0; i < args.size(); i++) cmd += (i ? " " : "") + quoteArg(args[i]);
    return cmd;
}
#else
/* runs args, waits, returns the exit code (stdout into *out when given) */
int run(const std::vector<std::string>& args, std::string* out) {
    std::vector<char*> av;
    for (auto& a : args) av.push_back(const_cast<char*>(a.c_str()));
    av.push_back(nullptr);
    posix_spawn_file_actions_t fa;
    posix_spawn_file_actions_init(&fa);
    int p[2] = {-1, -1};
    if (out) {
        if (pipe(p) != 0) return -1;
        posix_spawn_file_actions_adddup2(&fa, p[1], 1);
        posix_spawn_file_actions_addclose(&fa, p[0]);
        posix_spawn_file_actions_addclose(&fa, p[1]);
    }
    posix_spawn_file_actions_addopen(&fa, 2, "/dev/null", O_WRONLY, 0);
    pid_t pid;
    int rc = posix_spawnp(&pid, av[0], &fa, nullptr, av.data(), environ);
    posix_spawn_file_actions_destroy(&fa);
    if (out) {
        close(p[1]);
        if (rc == 0) {
            char buf[4096];
            ssize_t n;
            while ((n = read(p[0], buf, sizeof buf)) > 0) out->append(buf, (size_t)n);
        }
        close(p[0]);
    }
    if (rc != 0) return -1;
    int st = 0;
    while (waitpid(pid, &st, 0) < 0 && errno == EINTR) {
    }
    return WIFEXITED(st) ? WEXITSTATUS(st) : -1;
}
#endif

/* ---------------------------------------------------------------- folder dialog */
std::mutex gPickMu;
std::string gPicked;
std::atomic<bool> gPickBusy{false}, gPickDone{false};

std::string pickFolder(const std::string& prompt) {
    std::string out;
#ifdef _WIN32
    out = fe10_win_pick_folder(prompt.c_str());
#elif defined(__APPLE__)
    std::string esc;
    for (char c : prompt) esc += c == '"' ? std::string("\\\"") : std::string(1, c);
    if (run({"/usr/bin/osascript", "-e", "POSIX path of (choose folder with prompt \"" + esc + "\")"}, &out) != 0) out.clear();
#elif defined(FE10_HAVE_PORTAL)
    fe10_pick_result r = fe10_pick(SDL_FILEDIALOG_OPENFOLDER, prompt.c_str(), nullptr, 0, nullptr, "Choose");
    out = r.path;
    if (r.failed) fprintf(stderr, "fe10: folder dialog: no file chooser (xdg-desktop-portal)\n");
#else
    if (run({"zenity", "--file-selection", "--directory", "--title=" + prompt}, &out) != 0) out.clear();
#endif
    while (!out.empty() && (out.back() == '\n' || out.back() == '\r')) out.pop_back();
    while (out.size() > 1 && (out.back() == '/' || out.back() == '\\') && !(out.size() == 3 && out[1] == ':')) out.pop_back();
    return out;
}

}   /* namespace */
/* for checkpointmenu.cpp; both block: call them off the game thread. "" = cancelled */
std::string fe10_pick_folder(const std::string& prompt) { return pickFolder(prompt); }
std::string fe10_pick_checkpoints(const std::string& prompt) {   /* several files, one path per line */
    std::string out;
#ifdef _WIN32
    out = fe10_win_pick(prompt.c_str(), L"*.checkpoint");
#elif defined(__APPLE__)
    if (run({"/usr/bin/osascript", "-e", "set r to \"\"", "-e",
             "repeat with f in (choose file with prompt \"" + prompt + "\" of type {\"checkpoint\"} with multiple selections allowed)", "-e",
             "set r to r & POSIX path of f & linefeed", "-e", "end repeat", "-e", "r"}, &out) != 0) out.clear();
#elif defined(FE10_HAVE_PORTAL)
    static const SDL_DialogFileFilter kind[] = {{"Checkpoints", "checkpoint"}};
    fe10_pick_result r = fe10_pick(SDL_FILEDIALOG_OPENFILE, prompt.c_str(), kind, 1, nullptr, "Import", true);
    out = r.path;
    if (r.failed) fprintf(stderr, "fe10: file dialog: no file chooser (xdg-desktop-portal)\n");
#else
    if (run({"zenity", "--file-selection", "--multiple", "--separator=\n", "--file-filter=*.checkpoint", "--title=" + prompt}, &out) != 0) out.clear();
#endif
    while (!out.empty() && (out.back() == '\n' || out.back() == '\r')) out.pop_back();
    return out;
}
namespace {

/* ---------------------------------------------------------------- battle model generator */
std::mutex gGenMu;
std::string gGenMsg;   /* last result ("" = none) */
bool gGenRunning;
std::atomic<bool> gGenStop;   /* the game is being closed */
bool gGenUnpacking;    /* playing from a disc image: its files are written for the generator */
#ifdef _WIN32
HANDLE gGenProc;
#else
pid_t gGenPid = -1;
#endif

std::string statusPath() { return std::string(fe10_user_dir()) + "/battle_models_status.txt"; }
std::string logPath() { return std::string(fe10_user_dir()) + "/battle_models.log"; }
std::string readLine(const std::string& p) {
    std::string s;
    if (FILE* f = fopen(p.c_str(), "r")) {
        char b[1024];
        if (fgets(b, sizeof b, f)) s = b;
        fclose(f);
    }
    while (!s.empty() && (s.back() == '\n' || s.back() == '\r')) s.pop_back();
    return s;
}

/* the disc files for the generator when the game plays from an image; the script removes them */
std::string genDiscDir() { return std::string(fe10_user_dir()) + "/battle-models-disc"; }

const char* kScript = "tools/mods/build_battle_models.py";
std::string exeDir() {
    char b[4096] = "";
#if defined(_WIN32)
    GetModuleFileNameA(nullptr, b, sizeof b);
#elif defined(__APPLE__)
    uint32_t n = sizeof b;
    if (_NSGetExecutablePath(b, &n) != 0) b[0] = 0;
#else
    ssize_t n = readlink("/proc/self/exe", b, sizeof b - 1);
    b[n > 0 ? n : 0] = 0;
#endif
    return parent(b);
}
std::string sourceDir() {
    std::vector<std::string> c;
    if (const char* e = getenv("FE10_SOURCE_DIR"); e && *e) c.push_back(e);
    if (const char* s = fe10_setting("mods.source_dir", ""); s && *s) c.push_back(s);
#ifdef FE10_SOURCE_DIR
    c.push_back(FE10_SOURCE_DIR);
#endif
    for (std::string d = exeDir(); !d.empty(); d = parent(d)) c.push_back(d);
    for (const std::string& d : c)
        if (exists(d + "/" + kScript)) return d;
    /* a release: the builder it ships (modbuild.cpp) */
    std::string b = fe10_modbuilder_dir();
    return !b.empty() && exists(b + "/" + kScript) ? b : "";
}
/* Python 3: the command (Windows "py" needs "-3" after it) */
std::vector<std::string> python(const std::string& src) {
    if (const char* e = getenv("FE10_MODS_PYTHON"); e && *e) return {e};
    if (src == fe10_modbuilder_dir())   /* a release ships its own Python (-B: no .pyc files into the package) */
        if (std::string b = fe10_modbuilder_python(); exists(b)) return {b, "-B", "-E", "-s", "-X", "utf8"};
#ifdef _WIN32
    if (exists(src + "\\build\\venv\\Scripts\\python.exe")) return {src + "\\build\\venv\\Scripts\\python.exe"};
    char found[MAX_PATH];
    if (SearchPathA(nullptr, "py.exe", nullptr, MAX_PATH, found, nullptr)) return {found, "-3"};
    if (SearchPathA(nullptr, "python.exe", nullptr, MAX_PATH, found, nullptr) && !strstr(found, "WindowsApps")) return {found};
    return {};
#else
    for (const std::string& p : {src + "/build/venv/bin/python3", std::string("/opt/homebrew/bin/python3"),
                                 std::string("/usr/local/bin/python3"), std::string("/usr/bin/python3")})
        if (exists(p)) return {p};
    return {};
#endif
}

void finished(int code) {
    std::string st = readLine(statusPath());
    std::lock_guard lk{gGenMu};
    gGenRunning = false;
    if (code == 0 && st.compare(0, 4, "done") == 0)
        gGenMsg = "Battle models generated (" + st.substr(st.find(' ') == std::string::npos ? st.size() : st.find(' ') + 1) +
                  " models). Restart the game to use them.";
    else if (st.compare(0, 5, "error") == 0)
        gGenMsg = "Generating failed: " + st.substr(6) + " (log: " + logPath() + ")";
    else
        gGenMsg = "Generating failed (exit " + std::to_string(code) + "), see " + logPath();
    fprintf(stderr, "fe10: battle models: %s\n", gGenMsg.c_str());
}

/* under gGenMu; false: gGenMsg says why */
bool launchGenerator(const std::vector<std::string>& args, const std::string& src) {
    (void)src;
    remove(statusPath().c_str());
#ifdef _WIN32
    SECURITY_ATTRIBUTES sa{sizeof(sa), nullptr, TRUE};
    HANDLE log = CreateFileA(logPath().c_str(), GENERIC_WRITE, FILE_SHARE_READ, &sa, CREATE_ALWAYS, 0, nullptr);
    STARTUPINFOA si{};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESTDHANDLES;
    si.hStdInput = GetStdHandle(STD_INPUT_HANDLE);
    si.hStdOutput = log;
    si.hStdError = log;
    PROCESS_INFORMATION pi{};
    std::string cmd = cmdLine(args);
    std::vector<char> cb(cmd.begin(), cmd.end());
    cb.push_back(0);
    BOOL ok = CreateProcessA(nullptr, cb.data(), nullptr, nullptr, TRUE, CREATE_NO_WINDOW | BELOW_NORMAL_PRIORITY_CLASS,
                             nullptr, src.c_str(), &si, &pi);
    if (log != INVALID_HANDLE_VALUE) CloseHandle(log);
    if (!ok) {
        gGenMsg = "Python could not be started.";
        return false;
    }
    CloseHandle(pi.hThread);
    gGenProc = pi.hProcess;
#else
    std::vector<char*> av;
    std::vector<std::string> full = {"/usr/bin/nice", "-n", "10"};
    full.insert(full.end(), args.begin(), args.end());
    for (auto& a : full) av.push_back(const_cast<char*>(a.c_str()));
    av.push_back(nullptr);
    posix_spawn_file_actions_t fa;
    posix_spawn_file_actions_init(&fa);
    posix_spawn_file_actions_addopen(&fa, 0, "/dev/null", O_RDONLY, 0);
    posix_spawn_file_actions_addopen(&fa, 1, logPath().c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0644);
    posix_spawn_file_actions_adddup2(&fa, 1, 2);
    int rc = posix_spawn(&gGenPid, exists("/usr/bin/nice") ? av[0] : av[3], &fa, nullptr,
                         exists("/usr/bin/nice") ? av.data() : av.data() + 3, environ);
    posix_spawn_file_actions_destroy(&fa);
    if (rc != 0) {
        gGenPid = -1;
        gGenMsg = "Python could not be started.";
        return false;
    }
#endif
    return true;
}

} // namespace

extern "C" {

void fe10_pick_folder_async(const char* prompt) {
    if (gPickBusy.exchange(true)) return;
    std::string p = prompt ? prompt : "Choose a folder:";
    std::thread([p] {
        std::string r = pickFolder(p);
        {
            std::lock_guard lk{gPickMu};
            gPicked = r;
        }
        gPickDone = true;
        gPickBusy = false;
    }).detach();
}
int fe10_pick_folder_busy(void) { return gPickBusy.load() ? 1 : 0; }
int fe10_pick_folder_poll(char* buf, size_t n) {
    if (!gPickDone.exchange(false)) return 0;
    std::lock_guard lk{gPickMu};
    snprintf(buf, n, "%s", gPicked.c_str());
    return 1;
}

/* 1 when the generator can run here; else 0 and the reason in why */
int fe10_bmgen_available(char* why, size_t n) {
    std::string src = sourceDir();
    if (src.empty()) {
        snprintf(why, n, "Needs the port's source folder (with %s): set [mods] source_dir in settings.ini.", kScript);
        return 0;
    }
    if (python(src).empty()) {
        snprintf(why, n, "Needs Python 3 (python.org).");
        return 0;
    }
    snprintf(why, n, "%s", src.c_str());
    return 1;
}

int fe10_bmgen_start(void) {
    std::lock_guard lk{gGenMu};
    if (gGenRunning) return 1;
    if (fe10_modbuild_models()) {
        gGenMsg = "The battle models are already being built.";
        return 0;
    }
    std::string src = sourceDir();
    std::vector<std::string> py = python(src);
    if (src.empty() || py.empty()) {
        gGenMsg = src.empty() ? "The port's source folder was not found." : "Python 3 was not found.";
        return 0;
    }
    std::string mods = absPath(fe10_mods_dir()), files = absPath(fe10_dvd_root());
    const bool image = fe10_disc_active();
    std::vector<std::string> args = py;
    args.insert(args.end(), {src + "/" + kScript, "--files", image ? genDiscDir() : files, "--mods", mods + "/.new", "--status", statusPath()});
    if (image) args.push_back("--remove-files");
    if (const char* o = getenv("FE10_BMGEN_ONLY"); o && *o) args.insert(args.end(), {"--only", o});   /* tests */
    if (!image) {
        if (!launchGenerator(args, src)) return 0;
    } else {
        gGenUnpacking = true;
        std::thread([args, src] {
            std::error_code ec;
            std::filesystem::remove_all(genDiscDir(), ec);
            std::string err = fe10_disc_unpack(fe10_disc_path(), genDiscDir(),
                                               {"ymu", "zu", "FE10Anim.cms", "FE10Battle.cms", "FE10Data.cms"},
                                               nullptr, [] { return gGenStop.load(); });
            std::lock_guard lk{gGenMu};
            gGenUnpacking = false;
            if (err.empty() && !gGenStop && launchGenerator(args, src)) return;
            if (!err.empty()) gGenMsg = "Generating failed: " + err;
            gGenRunning = false;
            std::filesystem::remove_all(genDiscDir(), ec);
        }).detach();
    }
    gGenRunning = true;
    gGenMsg.clear();
    fprintf(stderr, "fe10: battle models: generating with %s (source %s)\n", py[0].c_str(), src.c_str());
    return 1;
}

/* the game is being closed or started again (os_rvl.cpp, savetransfer.cpp): stop what would leave
   disc files behind. A running generator goes on without the game and removes them itself. */
void fe10_builds_quit(void) {
    gGenStop = true;
    fe10_modbuild_stop();
    for (int k = 0; k < 100; k++) {
        {
            std::lock_guard lk{gGenMu};   /* the unpacking thread removes its files under it */
            if (!gGenUnpacking) return;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
}

int fe10_bmgen_running(void) {
    std::lock_guard lk{gGenMu};
    return gGenRunning;
}

/* 0 idle, 1 running, 2 = just finished successfully (once: rescan the mods); text for the menu */
int fe10_bmgen_poll(char* text, size_t n) {
    int code = -1;
    {
        std::lock_guard lk{gGenMu};
        if (gGenRunning && !gGenUnpacking) {
#ifdef _WIN32
            if (WaitForSingleObject(gGenProc, 0) == WAIT_OBJECT_0) {
                DWORD c = 1;
                GetExitCodeProcess(gGenProc, &c);
                CloseHandle(gGenProc);
                gGenProc = nullptr;
                code = (int)c;
            }
#else
            int st = 0;
            if (waitpid(gGenPid, &st, WNOHANG) == gGenPid) {
                code = WIFEXITED(st) ? WEXITSTATUS(st) : 128;
                gGenPid = -1;
            }
#endif
        }
    }
    if (code >= 0) {
        finished(code);
        std::lock_guard lk{gGenMu};
        snprintf(text, n, "%s", gGenMsg.c_str());
        return code == 0 ? 2 : 0;
    }
    std::lock_guard lk{gGenMu};
    if (gGenRunning) {
        if (gGenUnpacking) {
            snprintf(text, n, "Generating battle models: reading the disc ...");
            return 1;
        }
        std::string st = readLine(statusPath());
        int done = 0, total = 0;
        if (sscanf(st.c_str(), "progress %d %d", &done, &total) == 2 && total > 1)
            snprintf(text, n, "Generating battle models: %d of %d (the game keeps running) ...", done, total);
        else
            snprintf(text, n, "Generating battle models: starting ...");
        return 1;
    }
    snprintf(text, n, "%s", gGenMsg.c_str());
    return 0;
}

/* quitting the game: the generator keeps running on its own */

} // extern "C"
