/* Save export / import (mod menu page "Saves", docs/port/SAVE_TRANSFER.md).

   The game keeps all its saves in one file of its NAND data folder, FE10_US.dat (system block +
   6 save slots + 6 battle-save slots, docs/formats/save.md), plus banner.bin. Here the player can

     Export All Saves     a folder with FE10_US.dat + banner.bin: the Wii/Dolphin data folder as is
                          (copy it into Dolphin's Wii/title/00010000/52464545/data/ or import it here)
     Export Slot N        one .rdsave file: the slot and its battle save
     Import ...           from an exported folder or FE10_US.dat (also Dolphin's data folder or a Wii
                          NAND dump), a .rdsave file, or a Wii SD export data.bin (Data Management /
                          Dolphin "Export Wii Save"); either everything or one slot into a chosen slot

   Saves are never lost: before an import every current save file is copied to save_backups/
   (nand_host.cpp, the same folder as the automatic backups; the import stops if that copy fails),
   files are written through a temporary name + rename, and every block is checked (magic, CRC)
   before anything is written. An import restarts the game (execv of the same program) so that the
   game reads the new saves from the start; the confirmation says so.

   Dialogs: the macOS open/save panels through osascript and confirmations through
   CFUserNotification (both from a helper thread, no permissions needed); the file work itself runs
   on the game thread (fe10_saves_frame) where the game is never inside a save.

   Tests (no dialogs):
     FE10_SAVES_PICK=path         answer of the next file dialog
     FE10_SAVES_ANSWER=from,to    import choice: from = source slot 1..6 or 0 = all, to = slot 1..6
     FE10_SAVES_AT=F:cmd[;F:cmd]  at frame F run "export_all:PATH", "export:SLOT:PATH",
                                  "import:PATH:FROM:TO" (FROM 0 = all) directly, "slots" prints
                                  the slot list as the menu shows it
     FE10_SAVES_NO_RESTART=1      after an import print "fe10-saves: restart" and exit(0)
                                  also "por_import:PATH", "ask_por_import", "por_remove": the Path of
                                  Radiance save (card_host.cpp, docs/port/POR_TRANSFER.md) */
#include "fe10/gamemenu.h"
#include "fe10/mods.h"
#include "fe10/save_transfer.hpp"
#ifdef FE10_PRELAUNCH
#include "fe10/prelaunch.hpp"
#endif
#include "fe10/setup.h"
#include "fe10/update.h"

#include <imgui.h>
#if defined(_WIN32) || defined(__linux__)
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_messagebox.h>
#endif

#include <algorithm>
#include <atomic>
#include <cerrno>
#include <chrono>
#include <csignal>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <filesystem>
#include <functional>
#include <mutex>
#include <string>
#include <sys/stat.h>
#include <thread>
#include <vector>

#if defined(_WIN32)
#include <direct.h>
#include <io.h>
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include "winfolder.h"
#include <shellapi.h>
#else
#include <fcntl.h>
#include <spawn.h>
#include <sys/wait.h>
#include <unistd.h>
#endif

#if defined(__APPLE__)
#include <CoreFoundation/CoreFoundation.h>   /* CFUserNotification (macOS only) */
#include <crt_externs.h>
#include <mach-o/dyld.h>
#endif
#if defined(__linux__)
#include "fe10/filedialog.h"
#endif

#ifdef _WIN32
#define FE10_FILE_MANAGER "Explorer"
#elif defined(__linux__)
#define FE10_FILE_MANAGER "the file manager"
#else
#define FE10_FILE_MANAGER "Finder"
#endif

extern "C" const char* fe10_nand_data_dir(void);              /* nand_host.cpp */
extern "C" int fe10_por_import(const char* src, char* msg, int size);   /* card_host.cpp */
extern "C" int fe10_por_info(char* text, int size);
extern "C" int fe10_por_probe(const char* path);
extern "C" int fe10_por_remove(void);
#ifndef _WIN32
extern "C" void fe10_crash_log_end(void);                     /* crashreport.cpp */
#endif
#ifndef _WIN32
extern char** environ;
#endif

namespace {
using namespace fe10::saves;

std::string localDir() { return fe10_nand_data_dir(); }
std::string dirOf(const std::string& p) {
    size_t k = p.find_last_of("/\\");
    return k == std::string::npos ? "." : k == 0 ? "/" : p.substr(0, k);
}
bool isFile(const std::string& p) {
    struct stat st;
    return stat(p.c_str(), &st) == 0 && S_ISREG(st.st_mode);
}

std::vector<std::string> slotTexts(const Source& local) {
    std::vector<std::string> t;
    for (int i = 0; i < 6; i++)
        t.push_back(local.unreadable     ? "cannot be read"
                    : !local.err.empty() ? "damaged"
                    : local.full()       ? local.slotText(i)
                                         : "empty");
    return t;
}
bool nothingIn(const std::string& slot) { return slot == "empty" || slot == "damaged" || slot == "cannot be read"; }

/* the menu asks every frame: read the file again only when it changed, or once a second as long as it
   cannot be read. Never waits for the other program: this is the game's thread. */
std::vector<std::string> localSlotTexts() {
    static std::mutex mu;
#if defined(__APPLE__)
    static struct timespec lastM;
#else
    static time_t lastM = 0;
#endif
    static off_t lastSize = -1;
    static std::vector<std::string> cache;
    static bool again = false;
    static std::chrono::steady_clock::time_point tried;
    std::lock_guard lk{mu};
    struct stat st;
    bool have = stat((localDir() + "/FE10_US.dat").c_str(), &st) == 0;
#if defined(__APPLE__)
    if (!have) st.st_size = -2, st.st_mtimespec = {};
    bool changed = cache.empty() || st.st_size != lastSize || st.st_mtimespec.tv_sec != lastM.tv_sec ||
                   st.st_mtimespec.tv_nsec != lastM.tv_nsec;
#else
    if (!have) st.st_size = -2, st.st_mtime = 0;
    bool changed = cache.empty() || st.st_size != lastSize || st.st_mtime != lastM;
#endif
    const auto now = std::chrono::steady_clock::now();
    if (changed || (again && now - tried >= std::chrono::seconds(1))) {
        const Source saves = localSaves(false);
        cache = slotTexts(saves);
        again = saves.unreadable;
        tried = now;
        lastSize = st.st_size;
#if defined(__APPLE__)
        lastM = st.st_mtimespec;
#else
        lastM = st.st_mtime;
#endif
    }
    return cache;
}

/* restart the program so that the game reads the imported saves from the beginning. updated: another
   version lies in the program's place now (update.cpp): start that one */
[[noreturn]] void restart(bool updated = false) {
    fprintf(stderr, "fe10-saves: restart\n");
    fe10_builds_quit();
    if (!updated) fe10_update_clean_exit();
    fflush(nullptr);
    if (getenv("FE10_SAVES_NO_RESTART")) _exit(0);
#if defined(_WIN32) && defined(FE10_PRELAUNCH)
    // CreateProcess would leave the parent waiting on the old process handle.
    if (fe10_launcher_available()) _exit(fe10_return_to_launcher);
#endif
#if defined(_WIN32)
    _putenv_s("FE10_SAVES_AT", "");
    _putenv_s("FE10_NAND_TEMPLATE", "");
    _putenv_s("FE10_SAVES_PICK", "");
    _putenv_s("FE10_SAVES_ANSWER", "");
    char exe[4096] = "";
    if (GetModuleFileNameA(nullptr, exe, sizeof exe) > 0) {
        const char* cl = GetCommandLineA();
        std::vector<char> cmd(cl, cl + strlen(cl) + 1);
        STARTUPINFOA si{};
        si.cb = sizeof(si);
        PROCESS_INFORMATION pi{};
        if (CreateProcessA(exe, cmd.data(), nullptr, nullptr, FALSE, 0, nullptr, nullptr, &si, &pi)) {
            CloseHandle(pi.hThread);
            CloseHandle(pi.hProcess);
        } else {
            fprintf(stderr, "fe10-saves: restart failed (%lu)\n", (unsigned long)GetLastError());
        }
    }
    _exit(0);
#else
    /* the timer thread pokes game threads with SIGUSR2 (os_rvl.cpp, initPreempt). One that is still
       pending at execv reaches the new program before it has a handler and ends it. An ignored
       signal stays ignored across execv, until initPreempt sets the handler again. */
    signal(SIGUSR2, SIG_IGN);
    fe10_crash_log_end();
    unsetenv("FE10_SAVES_AT");          /* tests: do not import again */
    unsetenv("FE10_NAND_TEMPLATE");     /* tests: keep the imported saves */
    unsetenv("FE10_SAVES_PICK");
    unsetenv("FE10_SAVES_ANSWER");
#if defined(__APPLE__)
    char exe[4096];
    uint32_t n = sizeof exe;
    if (_NSGetExecutablePath(exe, &n) == 0) {
        for (int fd = 3; fd < 256; fd++) fcntl(fd, F_SETFD, FD_CLOEXEC);
        execv(exe, *_NSGetArgv());
        fprintf(stderr, "fe10-saves: restart failed (%s)\n", strerror(errno));
    }
#elif defined(__linux__)
    {   /* the same program with the same arguments (/proc/self/cmdline) */
        std::vector<char> cl;
        if (FILE* f = fopen("/proc/self/cmdline", "rb")) {
            char b[4096];
            size_t k;
            while ((k = fread(b, 1, sizeof b, f)) > 0) cl.insert(cl.end(), b, b + k);
            fclose(f);
        }
        std::vector<char*> av;
        for (size_t i = 0; i < cl.size(); i += strlen(&cl[i]) + 1) av.push_back(&cl[i]);
        av.push_back(nullptr);
        /* the package (AppImage) stays mounted as long as the pipe its starter handed over is open;
           without it libnod.so and the mod builder are gone after the restart */
        const char* image = getenv("APPIMAGE");
        const bool package = image && !updated;
        for (int fd = 3; fd < 256; fd++) {
            struct stat st;
            if (package && fstat(fd, &st) == 0 && S_ISFIFO(st.st_mode)) continue;
            fcntl(fd, F_SETFD, FD_CLOEXEC);
        }
        if (updated && image) {   /* /proc/self/exe is the old version, in its mounted package */
            av[0] = const_cast<char*>(image);
            execv(image, av.data());
        } else
            execv("/proc/self/exe", av.data());
        fprintf(stderr, "fe10-saves: restart failed (%s)\n", strerror(errno));
    }
#endif
    _exit(0);
#endif
}

/* ------------------------------------------------------------------ dialogs (helper thread) */

#if !defined(_WIN32)
int run(const std::vector<std::string>& args, std::string* out) {
#if defined(FE10_IOS)
    (void)args, (void)out;
    return -1;
#else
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
        posix_spawn_file_actions_addopen(&fa, 2, "/dev/null", O_WRONLY, 0);
    }
    pid_t pid;
    int rc = posix_spawn(&pid, av[0], &fa, nullptr, av.data(), environ);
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
#endif
}
std::string asQuote(const std::string& s) {
    std::string o = "\"";
    for (char c : s) {
        if (c == '"' || c == '\\') o += '\\';
        o += c;
    }
    return o + "\"";
}
#endif
/* open (save = false) or save panel; "" = cancelled */
std::string pickFile(bool save, const std::string& prompt, const std::string& defName = {}) {
    if (const char* e = getenv("FE10_SAVES_PICK"); e && *e) return e;
#if defined(_WIN32)
    return fe10_win_pick_file(save, prompt.c_str(),
                              "Radiant Dawn Saves (*.dat;*.rdsave;*.bin)\0*.dat;*.rdsave;*.bin\0All Files (*.*)\0*.*\0", defName.c_str());
#elif defined(__linux__)
    /* the desktop's file chooser (fe10/filedialog.h) */
    static const SDL_DialogFileFilter kFilters[] = {
        {"Radiant Dawn saves (FE10_US.dat, .rdsave, data.bin)", "dat;rdsave;bin"},
        {"All files", "*"},
    };
    const char* home = getenv("HOME");
    std::string start = std::string(home ? home : ".") + "/" + defName;
    fe10_pick_result r = fe10_pick(save ? SDL_FILEDIALOG_SAVEFILE : SDL_FILEDIALOG_OPENFILE, prompt.c_str(),
                                   save ? nullptr : kFilters, save ? 0 : 2, start.c_str());
    if (r.failed) fprintf(stderr, "fe10-saves: no file chooser (xdg-desktop-portal); FE10_SAVES_PICK=<path> sets the file\n");
    return r.path;
#else
    std::string script = save ? "POSIX path of (choose file name with prompt " + asQuote(prompt) + " default name " + asQuote(defName) +
                                    " default location (path to documents folder))"
                              : "POSIX path of (choose file with prompt " + asQuote(prompt) + " default location (path to documents folder))";
    std::string out;
    if (run({"/usr/bin/osascript", "-e", "tell me to activate", "-e", script}, &out) != 0) return "";
    while (!out.empty() && (out.back() == '\n' || out.back() == '\r')) out.pop_back();
    return out;
#endif
}

#if defined(_WIN32) || defined(__linux__)
/* message box with a list to choose from (the popup of the macOS alert): every entry is a line of the
   text and has its own button, named by the part before ":" or " (". Returns 0 and *pick = the entry,
   1 = Cancel, -1 = closed or no box */
int listAlert(const std::string& title, const std::string& msg, const char* cancel, const std::vector<std::string>& items, int* pick,
              int def, bool caution) {
    constexpr int kCancel = 1000;
    std::string text = msg;
    std::vector<std::string> names;
    for (auto& it : items) {
        text += "\n" + it;
        names.push_back(it.substr(0, std::min(it.find(':'), it.find(" ("))));
    }
    def = std::clamp(def, 0, (int)items.size() - 1);
    std::vector<SDL_MessageBoxButtonData> bt;
    for (int i = 0; i < (int)names.size(); i++)
        bt.push_back({i == def ? SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT : 0u, i, names[i].c_str()});
    bt.push_back({SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, kCancel, cancel});
    SDL_MessageBoxData d = {};
    d.flags = (caution ? SDL_MESSAGEBOX_WARNING : SDL_MESSAGEBOX_INFORMATION) | SDL_MESSAGEBOX_BUTTONS_LEFT_TO_RIGHT;
    d.title = title.c_str();
    d.message = text.c_str();
    d.numbuttons = (int)bt.size();
    d.buttons = bt.data();
    int r = -1;
    if (!SDL_ShowMessageBox(&d, &r)) {
        fprintf(stderr, "fe10-saves: no message box: %s\n", SDL_GetError());
        return -1;
    }
    if (r == kCancel) return 1;
    if (r < 0 || r >= (int)items.size()) return -1;
    if (pick) *pick = r;
    return 0;
}
#endif

#if defined(__APPLE__) && !defined(FE10_IOS)
CFStringRef cf(const std::string& s) { return CFStringCreateWithCString(nullptr, s.c_str(), kCFStringEncodingUTF8); }
/* alert with up to 3 buttons and an optional popup list; returns the button (0..2, -1 closed) and
   the popup choice in *pick */
int alert(const std::string& title, const std::string& msg, const char* b0, const char* b1, const char* b2 = nullptr,
          const std::vector<std::string>* popup = nullptr, int* pick = nullptr, int def = 0, bool caution = false) {
    std::vector<const void*> k, v;
    std::vector<CFTypeRef> own;
    auto add = [&](CFStringRef key, CFTypeRef val) {
        k.push_back(key);
        v.push_back(val);
        own.push_back(val);
    };
    add(kCFUserNotificationAlertHeaderKey, cf(title));
    add(kCFUserNotificationAlertMessageKey, cf(msg));
    add(kCFUserNotificationDefaultButtonTitleKey, cf(b0));
    if (b1) add(kCFUserNotificationAlternateButtonTitleKey, cf(b1));
    if (b2) add(kCFUserNotificationOtherButtonTitleKey, cf(b2));
    if (popup && !popup->empty()) {
        CFMutableArrayRef a = CFArrayCreateMutable(nullptr, 0, &kCFTypeArrayCallBacks);
        for (auto& p : *popup) {
            CFStringRef s = cf(p);
            CFArrayAppendValue(a, s);
            CFRelease(s);
        }
        add(kCFUserNotificationPopUpTitlesKey, a);
    }
    CFDictionaryRef d = CFDictionaryCreate(nullptr, k.data(), v.data(), (CFIndex)k.size(), &kCFTypeDictionaryKeyCallBacks,
                                           &kCFTypeDictionaryValueCallBacks);
    for (CFTypeRef o : own) CFRelease(o);
    SInt32 err = 0;
    CFOptionFlags fl = (caution ? kCFUserNotificationCautionAlertLevel : kCFUserNotificationNoteAlertLevel) |
                       (popup ? CFUserNotificationPopUpSelection(def) : 0);
    CFUserNotificationRef n = CFUserNotificationCreate(nullptr, 0, fl, &err, d);
    CFRelease(d);
    if (!n) return -1;
    CFOptionFlags r = 0;
    SInt32 rc = CFUserNotificationReceiveResponse(n, 0, &r);
    if (rc != 0) {
        CFRelease(n);
        return -1;
    }
    if (pick) {
        *pick = (int)((r >> 24) & 0xFF);   /* the selection comes back like CFUserNotificationPopUpSelection(n) */
        CFDictionaryRef rd = CFUserNotificationGetResponseDictionary(n);
        CFTypeRef sel = rd ? CFDictionaryGetValue(rd, kCFUserNotificationPopUpSelectionKey) : nullptr;
        int v;
        if (sel && CFGetTypeID(sel) == CFNumberGetTypeID() && CFNumberGetValue((CFNumberRef)sel, kCFNumberIntType, &v)) *pick = v;
    }
    CFRelease(n);
    switch (r & 3) {
        case kCFUserNotificationDefaultResponse: return 0;
        case kCFUserNotificationAlternateResponse: return 1;
        case kCFUserNotificationOtherResponse: return 2;
        default: return -1;
    }
}
#elif defined(_WIN32)
int alert(const std::string& title, const std::string& msg, const char* b0, const char* b1, const char* b2 = nullptr,
          const std::vector<std::string>* popup = nullptr, int* pick = nullptr, int def = 0, bool caution = false) {
    (void)b0;
    if (popup && !popup->empty()) return listAlert(title, msg, b1, *popup, pick, def, caution);
    UINT flags = (caution ? MB_ICONWARNING : MB_ICONINFORMATION);
    if (!b1) flags |= MB_OK;
    else if (b2) flags |= MB_YESNOCANCEL;
    else flags |= MB_OKCANCEL;
    int r = MessageBoxA(nullptr, msg.c_str(), title.c_str(), flags);
    if (r == IDOK || r == IDYES) return 0;
    if (r == IDNO) return 2;
    if (r == IDCANCEL) return 1;
    return -1;
}
#elif defined(__linux__)
/* SDL message box: buttons as given; a popup list goes to listAlert */
int alert(const std::string& title, const std::string& msg, const char* b0, const char* b1, const char* b2 = nullptr,
          const std::vector<std::string>* popup = nullptr, int* pick = nullptr, int def = 0, bool caution = false) {
    if (popup && !popup->empty()) return listAlert(title, msg, b1, *popup, pick, def, caution);
    SDL_MessageBoxButtonData bt[3];
    int n = 0;
    bt[n++] = {SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, 0, b0};
    if (b2) bt[n++] = {0, 2, b2};
    if (b1) bt[n++] = {SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, 1, b1};
    SDL_MessageBoxData d = {};
    d.flags = caution ? SDL_MESSAGEBOX_WARNING : SDL_MESSAGEBOX_INFORMATION;
    d.title = title.c_str();
    d.message = msg.c_str();
    d.numbuttons = n;
    d.buttons = bt;
    int r = -1;
    if (!SDL_ShowMessageBox(&d, &r)) return -1;
    return r;
}
#else
int alert(const std::string&, const std::string&, const char*, const char*, const char* = nullptr,
          const std::vector<std::string>* = nullptr, int* = nullptr, int = 0, bool = false) {
    return -1;
}
#endif

/* ------------------------------------------------------------------ state */

struct Job {
    enum { None, ExportAll, ExportSlot, Import } kind = None;
    int slot = -1, from = -1, to = -1;
    std::string path;
};
std::mutex gMu;
Job gJob;                     /* picked by the helper thread, done by the game thread */
std::string gStatus;          /* last result for the page ("!" prefix = warning) */
std::atomic<bool> gBusy{false};
std::atomic<int> gFrame{0};

void setStatus(const std::string& s) {
    std::lock_guard lk{gMu};
    gStatus = s;
}
void post(const Job& j) {
    std::lock_guard lk{gMu};
    gJob = j;
}

std::string stamp() {
    char b[32];
    time_t t = time(nullptr);
    strftime(b, sizeof b, "%Y-%m-%d %H.%M", localtime(&t));
    return b;
}

void dialogThread(std::function<void()> fn) {
    if (gBusy.exchange(true)) return;
    std::thread([fn] {
        fn();
        gBusy = false;
    }).detach();
}

void askExportAll() {
    dialogThread([] {
        std::string p = pickFile(true, "Export all Radiant Dawn saves to a new folder:", "Radiant Dawn Saves " + stamp());
        if (!p.empty()) post({Job::ExportAll, -1, -1, -1, p});
    });
}
void askExportSlot(int i) {
    dialogThread([i] {
        std::string p = pickFile(true, "Export save slot " + std::to_string(i + 1) + ":",
                                 "Radiant Dawn Slot " + std::to_string(i + 1) + " " + stamp() + ".rdsave");
        if (!p.empty()) post({Job::ExportSlot, i, -1, -1, p});
    });
}

/* the line above the entries where the list is part of the message (listAlert) */
std::string listHead(const char* t) {
#ifdef __APPLE__
    (void)t;
    return "";
#else
    return std::string("\n\n") + t;
#endif
}

std::string slotLine(int i, const std::string& t) { return "Slot " + std::to_string(i + 1) + ": " + t; }

void askImport(const std::string& given = {}) {
    dialogThread([given] {
        std::string p = !given.empty() ? given
                                       : pickFile(false, "Choose saves to import: an exported saves folder's FE10_US.dat, a .rdsave file, "
                                                         "Dolphin's FE10_US.dat or a Wii data.bin");
        if (p.empty()) return;
        Source s = readSource(p);
        if (!s.err.empty()) {
            setStatus("!" + s.err);
            if (!getenv("FE10_SAVES_ANSWER")) alert("Import saves", s.err, "OK", nullptr);
            return;
        }
        int from = 0, to = -1;
        const char* ans = getenv("FE10_SAVES_ANSWER");
        if (ans && *ans) {
            int a = 0, b = 0;
            sscanf(ans, "%d,%d", &a, &b);
            from = a - 1, to = b - 1;
            if (!s.full()) from = 0;
            post({Job::Import, -1, from, to, p});
            return;
        }
        const Source now = localSaves();   /* fresh, and it may wait: this is not the game's thread */
        const std::vector<std::string> mine = slotTexts(now);
        auto refuse = [](const std::string& why) {
            setStatus("!" + why);
            alert("Import saves", why, "OK", nullptr);
        };
        if (now.unreadable) return refuse(now.err);
        const std::string safe = "\n\nYour current saves are copied to the save_backups folder first. The game restarts "
                                 "after the import (progress since your last save is lost).";
        if (s.full()) {
            /* step 1: everything or one slot */
            std::vector<std::string> items = {"All saves (replaces every slot here)"};
            std::vector<int> map = {-1};
            for (int i = 0; i < 6; i++)
                if (s.has(i)) {
                    items.push_back(slotLine(i, s.slotText(i)));
                    map.push_back(i);
                }
            int pick = 0;
            std::string here;
            for (int i = 0; i < 6; i++) here += "\n" + slotLine(i, mine[i]);
            int b = alert("Import saves", "What do you want to import from this " + s.what + "?\n\nYour saves now:" + here + listHead("In the file:"),
                          "Continue", "Cancel", nullptr, &items, &pick);
            if (b != 0) return;
            from = map[std::clamp(pick, 0, (int)map.size() - 1)];
            if (from < 0) {
                if (alert("Replace all saves?", "All six slots and their battle saves are replaced by the imported ones." + safe,
                          "Replace All", "Cancel", nullptr, nullptr, nullptr, 0, true) != 0)
                    return;
                post({Job::Import, -1, -1, -1, p});
                return;
            }
        }
        /* step 2: the target slot */
        if (!now.err.empty())
            return refuse("Your save file here is damaged (FE10_US.dat). One slot cannot be imported into it, only \"all saves\".");
        std::vector<std::string> items;
        int def = s.full() ? from : std::clamp(s.rdSlot, 0, 5);
        for (int i = 0; i < 6; i++) items.push_back(slotLine(i, mine[i]));
        int pick = def;
        int b = alert("Import into which slot?",
                      "Import: " + s.slotText(from) +
                          "\n\nThe slot you choose is replaced (with its battle save)." + safe + listHead("Your saves now:"),
                      "Import", "Cancel", nullptr, &items, &pick, def, true);
        if (b != 0) return;
        to = std::clamp(pick, 0, 5);
        post({Job::Import, -1, from, to, p});
    });
}

void doJob(const Job& j) {
    std::string r;
    switch (j.kind) {
        case Job::ExportAll: r = exportAll(j.path); break;
        case Job::ExportSlot: r = exportSlot(j.slot, j.path); break;
        case Job::Import:
            r = importSaves(j.path, j.from, j.to);
            if (r.empty()) restart();
            break;
        default: return;
    }
    if (!r.empty() && r[0] == '!') fprintf(stderr, "fe10-saves: %s\n", r.c_str() + 1);
    setStatus(r);
}

void importPor(const std::string& p, const std::string& from);
void askPorImport();
void porRemove();

/* FE10_SAVES_AT=F:cmd;... */
void testCommands(int frame) {
    static const char* e = getenv("FE10_SAVES_AT");
    if (!e || !*e) return;
    std::string all = e;
    size_t pos = 0;
    while (pos <= all.size()) {
        size_t semi = all.find(';', pos);
        std::string c = all.substr(pos, semi == std::string::npos ? std::string::npos : semi - pos);
        pos = semi == std::string::npos ? all.size() + 1 : semi + 1;
        int f = atoi(c.c_str());
        size_t k = c.find(':');
        if (f != frame || k == std::string::npos) continue;
        std::string cmd = c.substr(k + 1);
        std::vector<std::string> f_;
        for (size_t q = 0;;) {
            size_t c2 = cmd.find(':', q);
            f_.push_back(cmd.substr(q, c2 == std::string::npos ? std::string::npos : c2 - q));
            if (c2 == std::string::npos) break;
            q = c2 + 1;
        }
        auto field = [&](size_t n) { return n < f_.size() ? f_[n] : std::string(); };
        Job j;
        if (field(0) == "export_all") j = {Job::ExportAll, -1, -1, -1, cmd.substr(11)};
        else if (field(0) == "export") j = {Job::ExportSlot, atoi(field(1).c_str()) - 1, -1, -1, field(2)};
        else if (field(0) == "import") j = {Job::Import, -1, atoi(field(2).c_str()) - 1, atoi(field(3).c_str()) - 1, field(1)};
        /* the menu's path (helper thread, FE10_SAVES_PICK / FE10_SAVES_ANSWER instead of dialogs) */
        else if (field(0) == "ask_export_all") askExportAll();
        else if (field(0) == "ask_export") askExportSlot(atoi(field(1).c_str()) - 1);
        else if (field(0) == "ask_import") askImport();
        else if (field(0) == "ask_import_dolphin") askImport(dolphinDat().string());
        else if (field(0) == "slots") {   /* the list as the menu shows it */
            for (const std::string& t : localSlotTexts()) fprintf(stderr, "fe10-saves: slot: %s\n", t.c_str());
            continue;
        }
        else if (field(0) == "por_import") { importPor(cmd.substr(11), "test"); continue; }
        else if (field(0) == "ask_por_import") askPorImport();
        else if (field(0) == "por_remove") { porRemove(); continue; }
        fprintf(stderr, "fe10-saves: test command at frame %d: %s\n", frame, cmd.c_str());
        doJob(j);
    }
}

std::string status(bool* warn) {
    std::lock_guard lk{gMu};
    *warn = !gStatus.empty() && gStatus[0] == '!';
    return *warn ? gStatus.substr(1) : gStatus;
}

void openInFinder(const std::string& p) {
    std::error_code ec;
    std::filesystem::create_directories(p, ec);
#if defined(_WIN32)
    std::thread([p] {
        HMODULE sh = LoadLibraryA("shell32.dll");
        if (!sh) return;
        using ShellExecFn = HINSTANCE(WINAPI*)(HWND, LPCSTR, LPCSTR, LPCSTR, LPCSTR, INT);
        auto pExec = (ShellExecFn)GetProcAddress(sh, "ShellExecuteA");
        if (pExec) pExec(nullptr, "open", p.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
    }).detach();
#elif defined(__linux__)
    std::thread([p] { run({"/usr/bin/env", "xdg-open", p}, nullptr); }).detach();
#else
    std::thread([p] { run({"/usr/bin/open", p}, nullptr); }).detach();
#endif
}
std::string backupsDir() { return dirOf(dirOf(dirOf(dirOf(dirOf(localDir()))))) + "/save_backups"; }

/* ---- Path of Radiance save (card_host.cpp): the GameCube memory card the game reads at a new game */
struct PorSource {
    std::string label, path;
};
/* Path of Radiance saves found on this computer: the PoR port's memory card folder and Dolphin's
   memory card A (GCI folder or raw image) */
std::vector<PorSource> porSources() {
    std::vector<PorSource> out;
    auto add = [&](const std::string& label, const std::string& p) {
        if (!p.empty() && fe10_por_probe(p.c_str())) out.push_back({label, p});
    };
#if defined(_WIN32)
    const char* a = getenv("APPDATA");
    const char* u = getenv("USERPROFILE");
    std::string ad = a ? a : "", up = u ? u : "";
    add("Path of Radiance port", ad + "\\FE9Port\\card_a");
    for (const std::string& d : {ad + "\\Dolphin Emulator", up + "\\Documents\\Dolphin Emulator"}) {
        add("Dolphin memory card A", d + "\\GC\\USA\\Card A");
        add("Dolphin memory card A", d + "\\GC\\MemoryCardA.USA.raw");
    }
#else
    const char* h = getenv("HOME");
    std::string home = h ? h : "";
#if defined(__linux__)
    const char* x = getenv("XDG_DATA_HOME");
    std::string data = x && *x == '/' ? std::string(x) : home + "/.local/share";
    add("Path of Radiance port", data + "/FE9Port/card_a");
    for (const std::string& d : {data + "/dolphin-emu", home + "/.var/app/org.DolphinEmu.dolphin-emu/data/dolphin-emu",
                                 home + "/.dolphin-emu"}) {
        add("Dolphin memory card A", d + "/GC/USA/Card A");
        add("Dolphin memory card A", d + "/GC/MemoryCardA.USA.raw");
    }
#else
    std::string as = home + "/Library/Application Support";
    add("Path of Radiance port", as + "/FE9Port/card_a");
    add("Path of Radiance port", as + "/Fire Emblem Path of Radiance/card_a");
    add("Dolphin memory card A", as + "/Dolphin/GC/USA/Card A");
    add("Dolphin memory card A", as + "/Dolphin/GC/MemoryCardA.USA.raw");
#endif
#endif
    /* one row per kind (the first one found) */
    std::vector<PorSource> uniq;
    for (const PorSource& s : out)
        if (std::none_of(uniq.begin(), uniq.end(), [&](const PorSource& t) { return t.label == s.label; })) uniq.push_back(s);
    return uniq;
}

/* the page is built every frame: look at the files at most every 2 seconds */
struct PorCache {
    time_t at = 0;
    std::string line;
    std::vector<PorSource> found;
    bool have = false;
} gPor;
std::string porLineNow();
void porRefresh(bool force = false) {
    time_t now = time(nullptr);
    if (!force && gPor.at && now - gPor.at < 2) return;
    gPor.at = now;
    gPor.line = porLineNow();
    char t[128];
    gPor.have = fe10_por_info(t, sizeof t) != 0;
    gPor.found = porSources();
}

/* the imported save, as one line for the page */
std::string porLineNow() {
    char t[128];
    int r = fe10_por_info(t, sizeof t);
    if (!r) return "No Path of Radiance save imported.";
    std::string l = std::string("Path of Radiance save imported") + (t[0] ? std::string(" (saved ") + t + ")" : std::string());
    return l + (r == 2 ? ", but it has no clear data (finish Path of Radiance and save the clear data first)."
                       : ": at a New Game the game offers its clear data.");
}

void importPor(const std::string& p, const std::string& from) {
    char msg[512];
    if (int r = fe10_por_import(p.c_str(), msg, sizeof msg)) {
        std::string s = "Path of Radiance save imported from " + from +
                        (r == 2 ? ". It has no clear data yet: the game only offers clear data (a finished game)."
                                : ". Start a New Game: the game asks whether to load its clear data.");
        setStatus(s);
        gPor.at = 0;
        fprintf(stderr, "fe10-saves: PoR save imported from %s (%s)\n", p.c_str(), msg);
    } else {
        setStatus("!Path of Radiance save not imported: " + std::string(msg) + ".");
        fprintf(stderr, "fe10-saves: PoR import of %s failed: %s\n", p.c_str(), msg);
        if (!getenv("FE10_SAVES_PICK")) alert("Import Path of Radiance save", std::string("Not imported: ") + msg + ".", "OK", nullptr);
    }
}
std::string baseOf(const std::string& p) {
    size_t s = p.find_last_of("/\\");
    return s == std::string::npos ? p : p.substr(s + 1);
}
void askPorImport() {
    dialogThread([] {
        std::string p = pickFile(false, "Choose a Path of Radiance (GameCube) save: a .gci file (Dolphin export, "
                                        "Dolphin's GCI folder or the Path of Radiance port's card_a folder) or a "
                                        "memory card image (.raw)");
        if (!p.empty()) importPor(p, baseOf(p));
    });
}
void porImportFrom(const PorSource& s) {
    dialogThread([s] { importPor(s.path, s.label); });
}
void porRemove() {
    fe10_por_remove();
    gPor.at = 0;
    setStatus("Path of Radiance save removed: new games start without it.");
}
} // namespace

/* ------------------------------------------------------------------ menu */

void fe10_rows_saves(GRows& r) {
    bool warn = false;
    std::string st = status(&warn);
    if (gBusy) r.push_back(grow_info("A dialog is open (it may be behind the game window).", true));
    else if (!st.empty()) {
        GRow i = grow_info(st, warn);
        i.wrap = true;
        r.push_back(i);
    }
    GRow a = grow_action("Export All Saves", askExportAll,
                         "Writes FE10_US.dat and banner.bin into a new folder: a copy of everything, usable in Dolphin too.");
    a.enabled = !gBusy;
    r.push_back(a);
    r.push_back(grow_info("Export one slot (with its battle save):"));
    std::vector<std::string> t = localSlotTexts();
    for (int i = 0; i < 6; i++) {
        std::string line = slotLine(i, t[i]), help = "Writes this slot and its battle save into one .rdsave file.";
        if (size_t p = line.find(" + Battle Save"); p != std::string::npos) {   /* the rest does not fit into the row */
            const size_t at = line.find_first_not_of(", ", p + 14);   /* "turn 3" or "1-5, turn 3" */
            if (at != std::string::npos) help = "Writes this slot and its Battle Save (" + line.substr(at) + ") into one .rdsave file.";
            line.resize(p + 9);
        }
        GRow s = grow_action(line, [i] { askExportSlot(i); }, help);
        s.enabled = !gBusy && !nothingIn(t[i]);
        r.push_back(s);
    }
    GRow im = grow_action("Import Saves", [] { askImport(); },
                          "An exported folder, a .rdsave file, Dolphin's FE10_US.dat or a Wii data.bin. Your saves are backed up "
                          "first; the game restarts.");
    im.enabled = !gBusy;
    r.push_back(im);
    static bool sDolphin = isFile(dolphinDat().string());   /* once: the page is built every frame */
    if (sDolphin) {
        GRow d = grow_action("Import from Dolphin", [] { askImport(dolphinDat().string()); },
                             "Your Dolphin saves of this game (Dolphin's Wii save folder on this Mac): all or one slot. "
                             "Your saves here are backed up first; the game restarts.");
        d.enabled = !gBusy;
        r.push_back(d);
    }
    porRefresh();
    r.push_back(grow_info("Path of Radiance (GameCube) clear data:"));
    GRow pl = grow_info(gPor.line);
    pl.wrap = true;
    r.push_back(pl);
    GRow pi = grow_action("Import Path of Radiance Save", [] { askPorImport(); },
                          "A .gci save or a memory card image (.raw). A New Game then offers its clear data: stronger "
                          "allies, old supports in the library.");
    pi.enabled = !gBusy;
    r.push_back(pi);
    for (const PorSource& src : gPor.found) {
        GRow f = grow_action("Import from " + src.label, [src] { porImportFrom(src); },
                             "The Path of Radiance save found at " + src.path + ".");
        f.enabled = !gBusy;
        r.push_back(f);
    }
    if (gPor.have)
        r.push_back(grow_action("Remove Path of Radiance Save", [] { porRemove(); },
                                "New games start without Path of Radiance data (as with no memory card). "
                                "Games that already loaded it keep it."));
    fe10_rows_save_folders(r);
    GRow n = grow_info("Dolphin: right-click the game, Open Wii Save Folder, and copy FE10_US.dat (and banner.bin) "
                       "from or into it while Dolphin is closed.");
    n.wrap = true;
    r.push_back(n);
}

void fe10_rows_save_folders(GRows& r) {
    r.push_back(grow_action("Show Backups in " FE10_FILE_MANAGER, [] { openInFinder(backupsDir()); },
                            "Copies of your saves: made at every start, before saving (every 10 minutes) and before every import."));
    r.push_back(grow_action("Show Save Folder in " FE10_FILE_MANAGER, [] { openInFinder(localDir()); },
                            "The folder the game saves to (FE10_US.dat, banner.bin)."));
}

[[noreturn]] void fe10_saves_restart() { restart(); }

/* Advanced View (mods.cpp) */
void fe10_saves_menu(void) {
    bool warn = false;
    std::string st = status(&warn);
    if (gBusy) ImGui::TextColored(ImVec4(1, 0.77f, 0.43f, 1), "A dialog is open (it may be behind the game window).");
    else if (!st.empty()) {
        if (warn) ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1, 0.77f, 0.43f, 1));
        ImGui::TextWrapped("%s", st.c_str());
        if (warn) ImGui::PopStyleColor();
    }
    ImGui::BeginDisabled(gBusy);
    if (ImGui::Button("Export all saves...")) askExportAll();
    ImGui::SameLine();
    if (ImGui::Button("Import saves...")) askImport();
    static bool sDolphin = isFile(dolphinDat().string());
    if (sDolphin) {
        ImGui::SameLine();
        if (ImGui::Button("Import from Dolphin...")) askImport(dolphinDat().string());
    }
    std::vector<std::string> t = localSlotTexts();
    for (int i = 0; i < 6; i++) {
        ImGui::PushID(i);
        ImGui::BeginDisabled(nothingIn(t[i]));
        if (ImGui::SmallButton("Export")) askExportSlot(i);
        ImGui::EndDisabled();
        ImGui::SameLine();
        ImGui::Text("%s", slotLine(i, t[i]).c_str());
        ImGui::PopID();
    }
    ImGui::EndDisabled();
    porRefresh();
    ImGui::SeparatorText("Path of Radiance (GameCube)");
    ImGui::TextWrapped("%s", gPor.line.c_str());
    ImGui::BeginDisabled(gBusy);
    if (ImGui::Button("Import Path of Radiance save...")) askPorImport();
    for (size_t i = 0; i < gPor.found.size(); i++) {
        ImGui::SameLine();
        ImGui::PushID((int)i + 100);
        if (ImGui::Button(("Import from " + gPor.found[i].label).c_str())) porImportFrom(gPor.found[i]);
        ImGui::PopID();
    }
    if (gPor.have) {
        ImGui::SameLine();
        if (ImGui::Button("Remove")) porRemove();
    }
    ImGui::EndDisabled();
    ImGui::PushTextWrapPos();
    ImGui::TextDisabled("Used as the memory card in slot A: start a New Game and the game asks whether to load the clear data.");
    ImGui::PopTextWrapPos();
    ImGui::Separator();
    if (ImGui::Button("Show backups in " FE10_FILE_MANAGER)) openInFinder(backupsDir());
    ImGui::SameLine();
    if (ImGui::Button("Show save folder")) openInFinder(localDir());
    ImGui::PushTextWrapPos();
    ImGui::TextDisabled("Before every import all saves are copied to save_backups; the game restarts after an import.");
    ImGui::PopTextWrapPos();
}

extern "C" void fe10_saves_frame(void) {
    int f = gFrame++;
    testCommands(f);
    Job j;
    {
        std::lock_guard lk{gMu};
        j = gJob;
        gJob = Job();
    }
    if (j.kind != Job::None) doJob(j);
}

/* modbuild.cpp "Restart Now": the same program again */
extern "C" void fe10_restart_game(void) { restart(); }
extern "C" void fe10_restart_updated(void) { restart(true); }
