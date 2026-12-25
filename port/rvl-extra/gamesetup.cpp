/* gamesetup.cpp: where Radiant Dawn.app finds the game files (docs/port/MAC_APP.md).

   The app ships without any game data. On the first start it asks for the player's own copy
   of Fire Emblem: Radiant Dawn (US, game ID RFEE01, revision 0 or 1):
     - a disc image (.wbfs, .iso, .rvz, .wia, .ciso, .gcz, ...): played from where it is
       (disc_image.cpp, docs/port/DISC_IMAGE.md); the launcher checks it with `dtk disc info` and
       extracts it with `dtk disc extract` into <user dir>/disc-images (about 2.9 GB), or
     - an already extracted disc (a folder with files/ and sys/, e.g. Dolphin's "Extract Entire
       Disc" or "Data Partition -> Extract Entire Partition"): used where it is, not copied.
   The image or folder is remembered in settings.ini ([game] root = ..., source = ...). Versions
   up to 0.3.0 unpacked an image to <user dir>/game: that folder is still used. Every tree is
   checked before use: sys/boot.bin starts with RFEE01, sys/fst.bin and files/ exist, and
   sys/main.dol has the SHA-1 of the corresponding US executable.

   Non-interactive (tests): FE10_DISC=<image or folder> replaces the dialogs; errors go to stderr and the process exits. Automated runs (FE10_OFFSCREEN, FE10_BOT, ...) never show a
   dialog either.

   port/ui/prelaunch.cpp drives the interactive desktop flow. Builds without the launcher
   (Linux, docs/port/LINUX.md) use the setup page (setupui.cpp, fe10/setup.h) instead, and the
   native dialogs below remain for builds without Aurora. */
#include "fe10/prelaunch.hpp"
#include "fe10/setup.h"

#if (defined(__APPLE__) && !defined(FE10_IOS)) || defined(_WIN32) || defined(__linux__)
#include <atomic>
#include <chrono>
#include <filesystem>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <system_error>

namespace {
namespace fs = std::filesystem;
constexpr char kGameId[] = "RFEE01";
constexpr const char* kDolSha1[] = {
    "1accc9a2d2dfaa00ba7aed41b53823876e328eb0",  // US Rev 0
    "d1b8deabfec5a96bf38945665ffe203867612c1c",  // US Rev 1
};
constexpr double kNeedBytes = 3.2e9;  // extracted disc + margin
// CMake records the executable that the native tables were generated from.
#ifdef FE10_BUILD_DOL_SHA1
constexpr const char* kBuildDolSha1 = FE10_BUILD_DOL_SHA1;
#else
constexpr const char* kBuildDolSha1 = "";
#endif
// Set from the UI thread to stop a running extraction.
std::atomic<bool> gCancelPrepare{false};
constexpr int kCancelled = -2;

bool isDir(const std::string& p);
bool isFile(const std::string& p);
std::string sha1File(const std::string& path);
unsigned long processId();

fs::path imageDirectory(const std::string& user) {
    return fs::path(user) / "disc-images";
}

const std::string& stagingName() {
    static const std::string name = "game.partial-" + std::to_string(processId()) + "-" +
        std::to_string(std::chrono::system_clock::now().time_since_epoch().count());
    return name;
}

std::string stagingPath(const std::string& user) {
    return (imageDirectory(user) / stagingName() / "disc").string();
}

void removeTree(const std::string& path) {
    std::error_code error;
    fs::remove_all(path, error);
    if (error) fprintf(stderr, "fe10-setup: could not remove old extraction (%s)\n", error.message().c_str());
}

std::string stageImage(const std::string& user, std::string& partial) {
    std::error_code error;
    const auto images = imageDirectory(user);
    fs::create_directories(images, error);
    if (error) return "Could not create the disc extraction folder (" + error.message() + ").";
    if (!fs::is_directory(fs::symlink_status(images, error)))
        return "The disc extraction path is not a profile folder.";
    partial = stagingPath(user);
    if (!fs::create_directory(fs::path(partial).parent_path(), error)) {
        partial.clear();
        return error ? "Could not create a temporary disc extraction folder (" + error.message() + ")."
                     : "The temporary extraction folder already exists. Restart the app before trying again.";
    }
    return {};
}

void removePartial(const std::string& part) {
    removeTree(fs::path(part).parent_path().string());
}

std::string managedPrefix() {
    return "game-" + std::to_string(processId()) + "-";
}

std::string finishImage(const std::string& part, const std::string& user, std::string& root) {
    // Keep the previous extraction reachable until settings point to the replacement.
    const auto now = std::chrono::system_clock::now().time_since_epoch().count();
    const auto destination = imageDirectory(user) / (managedPrefix() + std::to_string(now));
    std::error_code error;
    fs::rename(part, destination, error);
    if (error) {
        removePartial(part);
        return "Could not move the validated extraction into place (" + error.message() + ").";
    }
    removePartial(part);
    root = destination.string();
    return {};
}

std::string regionText(const std::string& id) {
    if (id.size() >= 4 && id.compare(0, 3, "RFE") == 0) {
        switch (id[3]) {
            case 'P': return "the European version (" + id + ")";
            case 'J': return "the Japanese version (" + id + ")";
            default: return "another version (" + id + ")";
        }
    }
    return "not Fire Emblem: Radiant Dawn (game ID " + (id.empty() ? std::string("unknown") : id) + ")";
}

std::string checkImage(const std::string& info, int& revision) {
    const auto game = info.find("Game ID: ");
    const auto id = game == std::string::npos ? std::string() : info.substr(game + 9, 6);
    if (id != kGameId)
        return "This disc is " + regionText(id) + ". Only the US version of Fire Emblem: Radiant Dawn (RFEE01) is supported.";
    const auto pos = info.find("Revision ");
    if (pos == std::string::npos) return "Could not read the disc revision.";
    const auto start = pos + 9;
    const auto rev = info.substr(start, info.find_first_of("\r\n", start) - start);
    if (rev != "0" && rev != "1") return "Only RFEE01 revisions 0 and 1 are supported.";
    revision = rev[0] - '0';
    return "";
}

// The revision is the one sys/main.dol identifies. sys/boot.bin holds the partition
// header, whose version byte (7) stays 0 on a Rev 1 disc.
std::string checkHeader(const std::string& root, int& revision) {
    const std::string sys = root + "/sys";
    char header[8];
    FILE* f = fopen((sys + "/boot.bin").c_str(), "rb");
    if (!f) return "Could not open sys/boot.bin.";
    const auto count = fread(header, 1, sizeof(header), f);
    fclose(f);
    if (count != sizeof(header)) return "Could not read the disc header in sys/boot.bin.";
    const std::string id(header, 6);
    if (id != kGameId)
        return "This is " + regionText(id) + ". Only the US version of Fire Emblem: Radiant Dawn (RFEE01) is supported.";
    const int stamped = static_cast<unsigned char>(header[7]);
    if (stamped > 1) return "Only RFEE01 revisions 0 and 1 are supported.";
    const auto hash = sha1File(sys + "/main.dol");
    if (hash.empty()) return "Could not verify sys/main.dol. Check that the file is readable.";
    revision = hash == kDolSha1[1] ? 1 : hash == kDolSha1[0] ? 0 : -1;
    if (revision < 0 || stamped > revision)
        return "sys/main.dol does not match RFEE01 (SHA-1 " + hash + ").";
    return {};
}

int builtRevision() {
    for (int revision = 0; revision < 2; ++revision)
        if (std::string(kDolSha1[revision]) == kBuildDolSha1) return revision;
    return -1;
}

// The native tables come from one revision's executable. The other revision's disc
// has not been verified with them, so refuse it. FE10_ALLOW_REVISION_MISMATCH=1
// lets a developer run that pair to verify it.
bool mismatchAllowed() {
    const char* value = getenv("FE10_ALLOW_REVISION_MISMATCH");
    return value && std::string(value) == "1";
}

std::string checkBuildRevision(int revision) {
    const int built = builtRevision();
    if (built < 0 || revision == built || mismatchAllowed()) return {};
    return "This build was made for RFEE01 revision " + std::to_string(built) + ". Your disc is revision " +
           std::to_string(revision) + ". Use a revision " + std::to_string(built) +
           " disc, or a build made from your disc.";
}

std::string checkTree(const std::string& root, int expectedRevision = -1) {
    const std::string sys = root + "/sys";
    if (!isDir(root + "/files") || !isFile(sys + "/boot.bin") || !isFile(sys + "/fst.bin") || !isFile(sys + "/main.dol"))
        return "The folder does not look like an extracted Wii disc (it needs files/ and sys/ with boot.bin, fst.bin and main.dol).";
    int revision;
    if (auto error = checkHeader(root, revision); !error.empty()) return error;
    if (expectedRevision >= 0 && revision != expectedRevision)
        return "The extracted revision does not match the disc image.";
    return checkBuildRevision(revision);
}

// Empty when the disc matches the build, or when either revision is unknown.
std::string revisionMismatch(const std::string& root) {
    int revision = -1;
    const int built = builtRevision();
    if (built < 0 || root.empty() || !checkHeader(root, revision).empty() || revision == built) return {};
    return "This build was made for RFEE01 revision " + std::to_string(built) + ". Your revision " +
           std::to_string(revision) + " disc is allowed for testing and has not been verified with it.";
}

void warnRevision(const std::string& root) {
    const auto warning = revisionMismatch(root);
    if (!warning.empty()) fprintf(stderr, "fe10-setup: warning: %s\n", warning.c_str());
}

std::string absolutePath(const std::string& path, std::string& result) {
    if (path.empty()) return "Choose a disc image or extracted folder.";
    std::error_code error;
    const auto absolute = fs::absolute(fs::path(path), error);
    if (error) return "Could not resolve the disc path (" + error.message() + ").";
    result = absolute.string();
    return {};
}
}  // namespace
#endif

#if (defined(__APPLE__) && !defined(FE10_IOS)) || defined(__linux__)
/* Linux shares this POSIX code: SHA-1 by fe10/sha1.h instead of CommonCrypto, the desktop's file
   chooser through xdg-desktop-portal (fe10/filedialog.h), SDL message boxes, statfs from <sys/vfs.h>. */
#ifdef __APPLE__
#include <CommonCrypto/CommonDigest.h>
#include <CoreFoundation/CoreFoundation.h>
#include <sys/mount.h>
#else
#include <SDL3/SDL_messagebox.h>
#include <sys/vfs.h>
#include "fe10/sha1.h"
#include "fe10/filedialog.h"
#endif
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <spawn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

#include <memory>
#include <string>
#include <vector>

#include "fe10/disc_image.h"
#include "fe10/mods.h"

extern char** environ;

namespace {
unsigned long processId() { return static_cast<unsigned long>(getpid()); }
bool isDir(const std::string& p) {
    struct stat st;
    return stat(p.c_str(), &st) == 0 && S_ISDIR(st.st_mode);
}
bool isFile(const std::string& p) {
    struct stat st;
    return stat(p.c_str(), &st) == 0 && S_ISREG(st.st_mode);
}
std::string parentOf(const std::string& p) {
    std::string s = p;
    while (s.size() > 1 && s.back() == '/') s.pop_back();
    size_t i = s.rfind('/');
    return i == std::string::npos ? "." : i == 0 ? "/" : s.substr(0, i);
}
std::string baseOf(const std::string& p) {
    std::string s = p;
    while (s.size() > 1 && s.back() == '/') s.pop_back();
    size_t i = s.rfind('/');
    return i == std::string::npos ? s : s.substr(i + 1);
}

bool automated() {
    static const char* const vars[] = {"FE10_BOT", "FE10_OFFSCREEN", "FE10_FAST", "FE10_HEADLESS", "FE10_AUTOPRESS",
                                       "FE10_QUIT_FRAME", "FE10_INPUT_SIM", "FE10_SHOT"};
    for (const char* v : vars)
        if (getenv(v)) return true;
    return false;
}

#ifndef __linux__
/* argv[0] is looked up in PATH when it has no '/'. Returns the exit status (-1: could not
   start, kCancelled: stopped because *cancel became true). out: the child's stdout (stderr
   goes to /dev/null then). */
int run(const std::vector<std::string>& args, std::string* out, const std::function<void()>& poll = {}, int intervalMs = 500,
        const std::atomic<bool>* cancel = nullptr) {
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
    for (;;) {
        const auto result = waitpid(pid, &st, (poll || cancel) ? WNOHANG : 0);
        if (result > 0) break;
        if (result < 0) {
            if (errno == EINTR) continue;
            return -1;
        }
        if (cancel && cancel->load()) {
            kill(pid, SIGKILL);
            while (waitpid(pid, &st, 0) < 0 && errno == EINTR) {}
            return kCancelled;
        }
        if (poll) poll();
        usleep(intervalMs * 1000);
    }
    return WIFEXITED(st) ? WEXITSTATUS(st) : -1;
}
#endif

#ifdef __linux__
std::string sha1File(const std::string& path) { return fe10_sha1_file_hex(path.c_str()); }
#else
std::string sha1File(const std::string& path) {
    FILE* f = fopen(path.c_str(), "rb");
    if (!f) return "";
    CC_SHA1_CTX c;
    CC_SHA1_Init(&c);
    std::vector<unsigned char> buf(1 << 16);
    size_t n;
    while ((n = fread(buf.data(), 1, buf.size(), f)) > 0) CC_SHA1_Update(&c, buf.data(), (CC_LONG)n);
    const bool readFailed = ferror(f) != 0;
    fclose(f);
    if (readFailed) return {};
    unsigned char d[CC_SHA1_DIGEST_LENGTH];
    CC_SHA1_Final(d, &c);
    char hex[CC_SHA1_DIGEST_LENGTH * 2 + 1];
    for (int i = 0; i < CC_SHA1_DIGEST_LENGTH; i++) snprintf(hex + i * 2, 3, "%02x", d[i]);
    return hex;
}
#endif

/* the extracted-disc root for a folder the player picked (the root itself, its DATA/
   partition folder, or the files/ or sys/ folder inside it) */
std::string findTree(const std::string& dir) {
    std::string d = dir;
    while (d.size() > 1 && d.back() == '/') d.pop_back();
    std::vector<std::string> cands = {d, d + "/DATA", d + "/P-RFEE"};
    std::string b = baseOf(d);
    if (b == "files" || b == "sys") cands.push_back(parentOf(d));
    for (auto& c : cands)
        if (isDir(c + "/files") && isDir(c + "/sys")) return c;
    return d;
}

#ifdef __linux__
/* ---- dialogs (Linux): SDL message boxes, the desktop's file chooser (fe10/filedialog.h) */
int alert(const std::string& title, const std::string& msg, const char* b0, const char* b1 = nullptr,
          const char* b2 = nullptr, bool stop = false) {
    SDL_MessageBoxButtonData bt[3];
    int n = 0;
    /* SDL lists the buttons as given; ids are the return values */
    bt[n++] = {SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, 0, b0};
    if (b2) bt[n++] = {0, 2, b2};
    if (b1) bt[n++] = {SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, 1, b1};
    SDL_MessageBoxData d = {};
    d.flags = stop ? SDL_MESSAGEBOX_ERROR : SDL_MESSAGEBOX_INFORMATION;
    d.title = title.c_str();
    d.message = msg.c_str();
    d.numbuttons = n;
    d.buttons = bt;
    int r = -1;
    if (!SDL_ShowMessageBox(&d, &r)) {
        fprintf(stderr, "fe10-setup: %s: %s\n", title.c_str(), msg.c_str());
        return -1;
    }
    return r;
}
/* The desktop's own file chooser (xdg-desktop-portal through SDL, fe10/filedialog.h): one dialog
   for both kinds: a disc image, or sys/main.dol of an extracted disc. "" = cancelled */
std::string choose(bool) {
    static const SDL_DialogFileFilter kFilters[] = {
        {"Wii disc images (.wbfs .iso .rvz .wia .ciso .gcz)", "wbfs;iso;rvz;wia;ciso;gcz;nfs;tgc"},
        {"Extracted disc: sys/main.dol", "dol"},
        {"All files", "*"},
    };
    const char* home = getenv("HOME");
    std::string loc = home ? std::string(home) + "/" : std::string();
    fe10_pick_result r = fe10_pick(SDL_FILEDIALOG_OPENFILE,
                                   "Radiant Dawn: choose your Fire Emblem: Radiant Dawn disc image (US, RFEE01), or sys/main.dol of an extracted disc",
                                   kFilters, 3, loc.empty() ? nullptr : loc.c_str(), "Use This Disc");
    if (r.failed) {
        alert("Radiant Dawn", "The file chooser could not be opened (xdg-desktop-portal is not running).\n\n"
              "Put the path of your disc image into settings.ini in ~/.local/share/Radiant Dawn:\n"
              "[game]\nroot = /path/to/your/disc.wbfs\n\n"
              "or start the game once with FE10_DISC=/path/to/your/disc.wbfs set.", "OK");
        exit(1);
    }
    std::string out = r.path;
    /* sys/main.dol of an extracted disc: the folder above sys/ */
    if (out.size() > 13 && out.compare(out.size() - 13, 13, "/sys/main.dol") == 0) out = out.substr(0, out.size() - 13);
    return out;
}
#else
/* ---- dialogs (CFUserNotification: floats above everything, needs no permissions) */
CFStringRef cf(const std::string& s) { return CFStringCreateWithCString(nullptr, s.c_str(), kCFStringEncodingUTF8); }
/* returns 0 = first button, 1 = second, 2 = third, -1 = closed */
int alert(const std::string& title, const std::string& msg, const char* b0, const char* b1 = nullptr,
          const char* b2 = nullptr, bool stop = false) {
    CFStringRef t = cf(title), m = cf(msg), c0 = cf(b0);
    CFStringRef c1 = b1 ? cf(b1) : nullptr, c2 = b2 ? cf(b2) : nullptr;
    CFOptionFlags r = 0;
    SInt32 rc = CFUserNotificationDisplayAlert(0, stop ? kCFUserNotificationStopAlertLevel : kCFUserNotificationNoteAlertLevel,
                                               nullptr, nullptr, nullptr, t, m, c0, c1, c2, &r);
    for (CFStringRef s : {t, m, c0, c1, c2})
        if (s) CFRelease(s);
    if (rc != 0) return -1;
    switch (r & 3) {
        case kCFUserNotificationDefaultResponse: return 0;
        case kCFUserNotificationAlternateResponse: return 1;
        case kCFUserNotificationOtherResponse: return 2;
        default: return -1;
    }
}
/* file / folder chooser through osascript (standard macOS open dialog); "" = cancelled */
std::string choose(bool folder) {
    std::string script = folder
        ? "POSIX path of (choose folder with prompt \"Choose the extracted Radiant Dawn disc (the folder with files and sys):\")"
        : "POSIX path of (choose file with prompt \"Choose your Fire Emblem: Radiant Dawn disc image (US, RFEE01):\")";
    std::string out;
    if (run({"/usr/bin/osascript", "-e", script}, &out) != 0) return "";
    while (!out.empty() && (out.back() == '\n' || out.back() == '\r')) out.pop_back();
    return out;
}

#endif

std::string findDtk(const std::string& exeDir) {
    if (const char* e = getenv("FE10_DTK"); e && *e) return e;
    for (std::string c : {exeDir + "/../Helpers/dtk", exeDir + "/dtk", exeDir + "/../libexec/radiant-dawn/dtk"})
        if (access(c.c_str(), X_OK) == 0) return c;
    return "dtk";   /* PATH */
}

/* Can this image be used? Extracts nothing. */
std::string inspectImage(const std::string& image, const std::string& dtk, int& revision) {
    std::string info;
    int rc = run({dtk, "disc", "info", image}, &info);
    if (rc == -1)
#ifdef __linux__
        return "The disc tool (dtk) could not be started. It is normally next to fe10_host; "
               "rebuild the game with tools/linux/build.sh.";
#else
        return "The disc tool (dtk) could not be started. It is normally inside the app (Contents/Helpers/dtk); "
               "rebuild the app with tools/macos/make_app.sh.";
#endif
    if (rc != 0) return "This file could not be read as a Wii disc image.";
    if (auto error = checkImage(info, revision); !error.empty()) return error;
    return checkBuildRevision(revision);
}

std::string extractImage(const std::string& image, const std::string& user, const std::string& dtk, std::string& root,
                         const std::function<void()>& poll = {}) {
    int rc;
    int revision;
    if (auto error = inspectImage(image, dtk, revision); !error.empty()) return error;
    struct statfs fs;
    if (statfs(user.c_str(), &fs) == 0 && (double)fs.f_bavail * fs.f_bsize < kNeedBytes)
        return "Not enough free disk space: the game files need about 3 GB in " + user + ".";
    std::string part;
    if (auto error = stageImage(user, part); !error.empty()) return error;
    fprintf(stderr, "fe10-setup: extracting %s -> %s\n", image.c_str(), part.c_str());
    rc = run({dtk, "disc", "extract", "-q", image, part}, nullptr, poll, 100, &gCancelPrepare);
    if (rc != 0) {
        removePartial(part);
        if (rc == kCancelled) return "The disc import was cancelled.";
        return "Extracting the disc failed (dtk exit code " + std::to_string(rc) + ").";
    }
    std::string err = checkTree(part, revision);
    if (!err.empty()) {
        removePartial(part);
        return err;
    }
    return finishImage(part, user, root);
}
}  // namespace

/* host_main.cpp appBundleSetup: the files/ folder to run from. Exits when the player cancels
   or (non-interactive) when the given disc does not work. */
extern "C" const char* fe10_game_setup(const char* userDir, const char*) {
    static std::string files;
    std::string user = userDir;
    /* 1. the remembered tree, 2. a tree extracted earlier into the user folder */
    std::string root = fe10_setting("game.root", "");
    const char* disc = getenv("FE10_DISC");
    if (!disc || !*disc) {
        for (const std::string& r : {root, user + "/game"}) {
            if (fe10_game_plays_image(r)) {
                files = r;
                return files.c_str();
            }
            if (!r.empty() && checkTree(r).empty()) {
                if (r != root) fe10::disc::save(r, fe10_setting("game.source", ""));
                warnRevision(r);
                files = r + "/files";
                return files.c_str();
            }
        }
    }
    bool ui = (!disc || !*disc) && !automated();
    if (!ui && (!disc || !*disc)) {
        if (std::string m = fe10_game_problem(); !m.empty()) fprintf(stderr, "fe10-setup: %s\n", m.c_str());
        fprintf(stderr, "fe10-setup: no game files configured; set FE10_DISC=<RFEE01 disc image or extracted folder> "
                        "or start the app normally to choose them\n");
        exit(1);
    }
    std::string msg =
        "Radiant Dawn needs your own copy of Fire Emblem: Radiant Dawn for the Wii "
        "(US version, game ID RFEE01, revision 0 or 1). No game data comes with this app.\n\n"
        "Choose a disc image (.wbfs, .iso, .rvz, ...) made from your disc, or a folder with "
        "the extracted disc (files and sys). The game is read from there, so leave the file where it is.";
    for (;;) {
        std::string src;
        bool folder = false;
        if (ui) {
#ifdef __linux__
            /* its title says what to pick; cancel = quit */
            src = choose(false);
            if (src.empty()) exit(0);
            folder = isDir(src);
#else
            int b = alert("Welcome to Radiant Dawn", msg, "Choose Disc Image…", "Quit", "Choose Extracted Folder…");
            if (b == 1 || b < 0) exit(0);
            folder = b == 2;
            src = choose(folder);
            if (src.empty()) continue;
#endif
        } else {
            src = disc;
            folder = isDir(src);
        }
        std::string r;
        auto err = absolutePath(src, src);
        if (err.empty() && !folder) {
            err = fe10_game_play_image(src, files);
            if (err.empty()) return files.c_str();
        } else if (err.empty()) {
            r = findTree(src);
            err = checkTree(r);
            if (err.empty()) err = fe10::disc::save(r, src);
        }
        if (err.empty()) {
            fprintf(stderr, "fe10-setup: using the extracted disc in %s\n", r.c_str());
            warnRevision(r);
            files = r + "/files";
            return files.c_str();
        }
        fe10::disc::discardPrepared(r, folder);
        fprintf(stderr, "fe10-setup: %s: %s\n", src.c_str(), err.c_str());
        if (!ui) exit(1);
        if (alert("This copy cannot be used", err, "Choose Again", "Quit", nullptr, true) != 0) exit(0);
    }
}
#elif defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <commdlg.h>
#include "winfolder.h"
#include <bcrypt.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include <filesystem>
#include <string>
#include <vector>

#include "fe10/disc_image.h"
#include "fe10/mods.h"

namespace {
unsigned long processId() { return GetCurrentProcessId(); }
bool isDir(const std::string& p) {
    DWORD a = GetFileAttributesA(p.c_str());
    return a != INVALID_FILE_ATTRIBUTES && (a & FILE_ATTRIBUTE_DIRECTORY) != 0;
}
bool isFile(const std::string& p) {
    DWORD a = GetFileAttributesA(p.c_str());
    return a != INVALID_FILE_ATTRIBUTES && (a & FILE_ATTRIBUTE_DIRECTORY) == 0;
}
std::string trimSlash(std::string s) {
    while (s.size() > 1 && (s.back() == '/' || s.back() == '\\')) {
        if (s.size() == 3 && s[1] == ':') break;
        s.pop_back();
    }
    return s;
}
std::string parentOf(const std::string& p) {
    std::string s = trimSlash(p);
    size_t i = s.find_last_of("/\\");
    return i == std::string::npos ? "." : i == 0 ? "/" : s.substr(0, i);
}
std::string baseOf(const std::string& p) {
    std::string s = trimSlash(p);
    size_t i = s.find_last_of("/\\");
    return i == std::string::npos ? s : s.substr(i + 1);
}

bool automated() {
    static const char* const vars[] = {"FE10_BOT", "FE10_OFFSCREEN", "FE10_FAST", "FE10_HEADLESS", "FE10_AUTOPRESS",
                                       "FE10_QUIT_FRAME", "FE10_INPUT_SIM", "FE10_SHOT"};
    for (const char* v : vars)
        if (getenv(v)) return true;
    return false;
}

std::string quoteArg(const std::string& a) {
    if (!a.empty() && a.find_first_of(" \t\n\v\"") == std::string::npos) return a;
    std::string o = "\"";
    for (size_t i = 0; i < a.size(); i++) {
        size_t bs = 0;
        while (i < a.size() && a[i] == '\\') { bs++; i++; }
        if (i == a.size()) {
            o.append(bs * 2, '\\');
        } else if (a[i] == '"') {
            o.append(bs * 2 + 1, '\\');
            o.push_back('"');
        } else {
            o.append(bs, '\\');
            o.push_back(a[i]);
        }
    }
    o.push_back('"');
    return o;
}

int run(const std::vector<std::string>& args, std::string* out, const std::function<void()>& poll = {}, int intervalMs = 500,
        const std::atomic<bool>* cancel = nullptr) {
    if (args.empty()) return -1;
    std::string cmd;
    for (size_t i = 0; i < args.size(); i++) {
        if (i) cmd.push_back(' ');
        cmd += quoteArg(args[i]);
    }
    HANDLE rPipe = nullptr, wPipe = nullptr, nul = nullptr;
    STARTUPINFOA si{};
    si.cb = sizeof(si);
    if (out) {
        SECURITY_ATTRIBUTES sa{sizeof(sa), nullptr, TRUE};
        if (!CreatePipe(&rPipe, &wPipe, &sa, 0)) return -1;
        SetHandleInformation(rPipe, HANDLE_FLAG_INHERIT, 0);
        nul = CreateFileA("NUL", GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, &sa, OPEN_EXISTING, 0, nullptr);
        si.dwFlags = STARTF_USESTDHANDLES;
        si.hStdInput = GetStdHandle(STD_INPUT_HANDLE);
        si.hStdOutput = wPipe;
        si.hStdError = nul != INVALID_HANDLE_VALUE ? nul : wPipe;
    }
    PROCESS_INFORMATION pi{};
    std::vector<char> cmdBuf(cmd.begin(), cmd.end());
    cmdBuf.push_back('\0');
    BOOL ok = CreateProcessA(nullptr, cmdBuf.data(), nullptr, nullptr, out != nullptr,
                             CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi);
    if (wPipe) CloseHandle(wPipe);
    if (nul && nul != INVALID_HANDLE_VALUE) CloseHandle(nul);
    if (!ok) {
        if (rPipe) CloseHandle(rPipe);
        return -1;
    }
    if (out && rPipe) {
        char buf[4096];
        DWORD got = 0;
        while (ReadFile(rPipe, buf, sizeof buf, &got, nullptr) && got > 0) out->append(buf, got);
        CloseHandle(rPipe);
    }
    while (WaitForSingleObject(pi.hProcess, (poll || cancel) ? intervalMs : INFINITE) == WAIT_TIMEOUT) {
        if (cancel && cancel->load()) {
            TerminateProcess(pi.hProcess, 1);
            WaitForSingleObject(pi.hProcess, INFINITE);
            CloseHandle(pi.hThread);
            CloseHandle(pi.hProcess);
            return kCancelled;
        }
        if (poll) poll();
    }
    DWORD code = 1;
    GetExitCodeProcess(pi.hProcess, &code);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    return (int)code;
}

std::string sha1File(const std::string& path) {
    HMODULE bc = LoadLibraryA("bcrypt.dll");
    if (!bc) return "";
    using OpenAlgFn = NTSTATUS(WINAPI*)(BCRYPT_ALG_HANDLE*, LPCWSTR, LPCWSTR, ULONG);
    using CloseAlgFn = NTSTATUS(WINAPI*)(BCRYPT_ALG_HANDLE, ULONG);
    using CreateHashFn = NTSTATUS(WINAPI*)(BCRYPT_ALG_HANDLE, BCRYPT_HASH_HANDLE*, PUCHAR, ULONG, PUCHAR, ULONG, ULONG);
    using HashDataFn = NTSTATUS(WINAPI*)(BCRYPT_HASH_HANDLE, PUCHAR, ULONG, ULONG);
    using FinishHashFn = NTSTATUS(WINAPI*)(BCRYPT_HASH_HANDLE, PUCHAR, ULONG, ULONG);
    using DestroyHashFn = NTSTATUS(WINAPI*)(BCRYPT_HASH_HANDLE);
    auto pOpen = (OpenAlgFn)GetProcAddress(bc, "BCryptOpenAlgorithmProvider");
    auto pClose = (CloseAlgFn)GetProcAddress(bc, "BCryptCloseAlgorithmProvider");
    auto pCreate = (CreateHashFn)GetProcAddress(bc, "BCryptCreateHash");
    auto pData = (HashDataFn)GetProcAddress(bc, "BCryptHashData");
    auto pFinish = (FinishHashFn)GetProcAddress(bc, "BCryptFinishHash");
    auto pDestroy = (DestroyHashFn)GetProcAddress(bc, "BCryptDestroyHash");
    if (!pOpen || !pClose || !pCreate || !pData || !pFinish || !pDestroy) return "";

    FILE* f = fopen(path.c_str(), "rb");
    if (!f) return "";
    BCRYPT_ALG_HANDLE alg = nullptr;
    BCRYPT_HASH_HANDLE hash = nullptr;
    if (pOpen(&alg, BCRYPT_SHA1_ALGORITHM, nullptr, 0) < 0) { fclose(f); return ""; }
    if (pCreate(alg, &hash, nullptr, 0, nullptr, 0, 0) < 0) { pClose(alg, 0); fclose(f); return ""; }
    std::vector<unsigned char> buf(1 << 16);
    size_t n;
    NTSTATUS st = 0;
    while ((n = fread(buf.data(), 1, buf.size(), f)) > 0 && st >= 0)
        st = pData(hash, buf.data(), (ULONG)n, 0);
    const bool readFailed = ferror(f) != 0;
    fclose(f);
    unsigned char d[20]{};
    if (!readFailed && st >= 0) st = pFinish(hash, d, sizeof d, 0);
    pDestroy(hash);
    pClose(alg, 0);
    if (readFailed || st < 0) return "";
    char hex[41];
    for (int i = 0; i < 20; i++) snprintf(hex + i * 2, 3, "%02x", d[i]);
    return hex;
}

std::string findTree(const std::string& dir) {
    std::string d = trimSlash(dir);
    std::vector<std::string> cands = {d, d + "/DATA", d + "/P-RFEE"};
    std::string b = baseOf(d);
    if (b == "files" || b == "sys") cands.push_back(parentOf(d));
    for (auto& c : cands)
        if (isDir(c + "/files") && isDir(c + "/sys")) return c;
    return d;
}

std::string choose(bool folder) {
    if (folder) return fe10_win_pick_folder("Choose the extracted Radiant Dawn disc (the folder with files and sys)");
    HMODULE cd = LoadLibraryA("comdlg32.dll");
    if (!cd) return "";
    using OpenFn = BOOL(WINAPI*)(LPOPENFILENAMEA);
    auto pOpen = (OpenFn)GetProcAddress(cd, "GetOpenFileNameA");
    if (!pOpen) return "";
    char file[MAX_PATH] = "";
    OPENFILENAMEA ofn{};
    ofn.lStructSize = sizeof(ofn);
    ofn.lpstrFilter = "Wii Disc Images (*.wbfs;*.iso;*.rvz;*.wia;*.ciso;*.gcz)\0*.wbfs;*.iso;*.rvz;*.wia;*.ciso;*.gcz\0All Files (*.*)\0*.*\0";
    ofn.lpstrFile = file;
    ofn.nMaxFile = sizeof(file);
    ofn.lpstrTitle = "Choose your Fire Emblem: Radiant Dawn disc image (US, RFEE01)";
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
    return pOpen(&ofn) ? std::string(file) : std::string();
}

std::string findDtk(const std::string& exeDir) {
    if (const char* e = getenv("FE10_DTK"); e && *e) return e;
    for (std::string c : {exeDir + "/dtk.exe", exeDir + "/../Helpers/dtk.exe", exeDir + "/dtk"})
        if (isFile(c)) return c;
    return "dtk.exe";
}

/* Can this image be used? Extracts nothing. */
std::string inspectImage(const std::string& image, const std::string& dtk, int& revision) {
    std::string info;
    int rc = run({dtk, "disc", "info", image}, &info);
    if (rc == -1)
        return "The disc tool (dtk.exe) could not be started. Place dtk.exe next to fe10_host.exe or set FE10_DTK.";
    if (rc != 0) return "This file could not be read as a Wii disc image.";
    if (auto error = checkImage(info, revision); !error.empty()) return error;
    return checkBuildRevision(revision);
}

std::string extractImage(const std::string& image, const std::string& user, const std::string& dtk, std::string& root,
                         const std::function<void()>& poll = {}) {
    int revision;
    if (auto error = inspectImage(image, dtk, revision); !error.empty()) return error;
    ULARGE_INTEGER avail{};
    if (GetDiskFreeSpaceExA(user.c_str(), &avail, nullptr, nullptr) && (double)avail.QuadPart < kNeedBytes)
        return "Not enough free disk space: the game files need about 3 GB in " + user + ".";
    std::string part;
    if (auto error = stageImage(user, part); !error.empty()) return error;
    fprintf(stderr, "fe10-setup: extracting %s -> %s\n", image.c_str(), part.c_str());
    const int rc = run({dtk, "disc", "extract", "-q", image, part}, nullptr, poll, 100, &gCancelPrepare);
    if (rc != 0) {
        removePartial(part);
        if (rc == kCancelled) return "The disc import was cancelled.";
        return "Extracting the disc failed (dtk exit code " + std::to_string(rc) + ").";
    }
    std::string err = checkTree(part, revision);
    if (!err.empty()) {
        removePartial(part);
        return err;
    }
    return finishImage(part, user, root);
}
}  // namespace

extern "C" const char* fe10_game_setup(const char* userDir, const char*) {
    static std::string files;
    std::string user = userDir ? userDir : fe10_user_dir();
    std::string root = fe10_setting("game.root", "");
    const char* disc = getenv("FE10_DISC");
    if (!disc || !*disc) {
        for (const std::string& r : {root, user + "/game"}) {
            if (fe10_game_plays_image(r)) {
                files = r;
                return files.c_str();
            }
            if (!r.empty() && checkTree(r).empty()) {
                if (r != root) fe10::disc::save(r, fe10_setting("game.source", ""));
                warnRevision(r);
                files = r + "/files";
                return files.c_str();
            }
        }
    }
    bool ui = (!disc || !*disc) && !automated();
    if (!ui && (!disc || !*disc)) {
        if (std::string m = fe10_game_problem(); !m.empty()) fprintf(stderr, "fe10-setup: %s\n", m.c_str());
        fprintf(stderr, "fe10-setup: no game files configured; set FE10_DISC=<RFEE01 disc image or extracted folder> "
                        "or start the app normally to choose them\n");
        exit(1);
    }
    std::string msg =
        "Radiant Dawn needs your own copy of Fire Emblem: Radiant Dawn for the Wii "
        "(US version, game ID RFEE01, revision 0 or 1). No game data comes with this app.\n\n"
        "Yes: Choose a disc image (.wbfs, .iso, .rvz, ...)\n"
        "No: Choose an already extracted disc folder (files and sys)\n"
        "Cancel: Quit\n\n"
        "The game is read from there, so leave the file where it is.";
    for (;;) {
        std::string src;
        bool folder = false;
        if (ui) {
            int b = MessageBoxA(nullptr, msg.c_str(), "Welcome to Radiant Dawn", MB_YESNOCANCEL | MB_ICONINFORMATION);
            if (b == IDCANCEL || b == 0) exit(0);
            folder = (b == IDNO);
            src = choose(folder);
            if (src.empty()) continue;
        } else {
            src = disc;
            folder = isDir(src);
        }
        std::string r;
        auto err = absolutePath(src, src);
        if (err.empty() && !folder) {
            err = fe10_game_play_image(src, files);
            if (err.empty()) return files.c_str();
        } else if (err.empty()) {
            r = findTree(src);
            err = checkTree(r);
            if (err.empty()) err = fe10::disc::save(r, src);
        }
        if (err.empty()) {
            fprintf(stderr, "fe10-setup: using the extracted disc in %s\n", r.c_str());
            warnRevision(r);
            files = r + "/files";
            return files.c_str();
        }
        fe10::disc::discardPrepared(r, folder);
        fprintf(stderr, "fe10-setup: %s: %s\n", src.c_str(), err.c_str());
        if (!ui) exit(1);
        if (MessageBoxA(nullptr, err.c_str(), "This copy cannot be used", MB_RETRYCANCEL | MB_ICONERROR) != IDRETRY)
            exit(0);
    }
}
#endif

#if (defined(__APPLE__) && !defined(FE10_IOS)) || defined(_WIN32) || defined(__linux__)
namespace fe10::disc {
// Reuse the platform's argument quoting and wait for the game to release
// the profile before exposing save imports and mod changes again.
int runSession(const std::string& executable, const std::string& files, const std::function<void()>& poll,
               bool withoutMods) {
    return run({executable, withoutMods ? unmoddedSessionArgument : gameSessionArgument, files},
               nullptr, poll, 50);
}

int runCampaign(const std::string& executable, const std::string& package, const std::string& files,
                const std::function<void()>& poll) {
    return run({executable, campaignArgument, package, files}, nullptr, poll, 50);
}

bool interactive() {
    const char* disc = getenv("FE10_DISC");
    return (!disc || !*disc) && !automated();
}

std::string installed(std::string& root) {
    root.clear();
    std::string candidate = fe10_setting("game.root", "");
    if (candidate.empty()) {
        candidate = std::string(fe10_user_dir()) + "/game"; // original extraction location
        if (!isDir(candidate)) return {};
    }
    if (!isDir(candidate)) return "The installed game folder is missing or inaccessible. Choose it again to continue.";
    if (auto error = checkTree(candidate); !error.empty()) return error;
    root = candidate;
    return {};
}

int revision(const std::string& root) {
    int number = -1;
    return !root.empty() && checkHeader(root, number).empty() ? number : -1;
}

int buildRevision() { return builtRevision(); }

std::string revisionNotice(const std::string& root) { return revisionMismatch(root); }

void cancelPrepare() { gCancelPrepare = true; }

std::string source() {
    const auto path = fs::path(fe10_setting("game.source", "")).generic_u8string();
    return {path.begin(), path.end()};
}

std::string partialPath() {
    return stagingPath(fe10_user_dir());
}

std::string prepare(std::string& source, bool folder, const std::string& exeDir, std::string& root,
                    const std::function<void()>& poll) {
    root.clear();
    gCancelPrepare = false;
#ifdef _WIN32
    // SDL returns UTF-8. Existing setup, settings and dtk use the process code page.
    if (GetACP() != CP_UTF8) {
        const int length = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, source.c_str(), -1, nullptr, 0);
        std::wstring wide(length, L'\0');
        if (!length || !MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, source.c_str(), -1, wide.data(), length))
            return "Windows could not read this path.";
        BOOL substituted = FALSE;
        const int bytes = WideCharToMultiByte(CP_ACP, WC_NO_BEST_FIT_CHARS, wide.c_str(), -1, nullptr, 0, nullptr, nullptr);
        std::string native(bytes, '\0');
        if (!bytes || !WideCharToMultiByte(CP_ACP, WC_NO_BEST_FIT_CHARS, wide.c_str(), -1, native.data(), bytes,
                                          nullptr, &substituted) || substituted)
            return "Choose a path that uses characters supported by your Windows system locale.";
        native.pop_back();
        source = std::move(native);
    }
#endif
    if (auto error = absolutePath(source, source); !error.empty()) return error;
    if (folder) {
        auto candidate = findTree(source);
        if (auto error = checkTree(candidate); !error.empty()) return error;
        root = std::move(candidate);
        return {};
    }
    return extractImage(source, fe10_user_dir(), findDtk(exeDir), root, poll);
}

namespace {
// Extractions are caches inside the profile. Once settings point elsewhere, remove
// the one they replaced and leftovers too old to belong to a running import.
void removeStaleExtractions(const std::string& current, const std::string& previous) {
    const auto images = imageDirectory(fe10_user_dir());
    std::error_code error;
    // Without a readable selection there is nothing to compare against. Keep everything.
    if (current.empty() || !fs::exists(fs::path(current), error) || error) return;
    if (!fs::is_directory(fs::symlink_status(images, error))) return;
    const auto cutoff = fs::file_time_type::clock::now() - std::chrono::hours(24);
    std::vector<fs::path> stale;
    for (fs::directory_iterator it(images, error), end; !error && it != end; it.increment(error)) {
        const auto& path = it->path();
        const auto name = path.filename().string();
        const bool extraction = name.compare(0, 5, "game-") == 0;
        const bool partial = name.compare(0, 13, "game.partial-") == 0;
        std::error_code entryError;
        if ((!extraction && !partial) || name == stagingName() ||
            !fs::is_directory(it->symlink_status(entryError)) || entryError) continue;
        // Never guess about the folder in use: skip the entry if the comparison fails.
        const bool inUse = fs::equivalent(path, fs::path(current), entryError);
        if (inUse || entryError) continue;
        const bool replaced = extraction && !previous.empty() && fs::equivalent(path, fs::path(previous), entryError);
        entryError.clear();
        const auto modified = fs::last_write_time(path, entryError);
        if (replaced || (!entryError && modified < cutoff)) stale.push_back(path);
    }
    for (const auto& path : stale) {
        fprintf(stderr, "fe10-setup: removing unused extraction %s\n", path.filename().string().c_str());
        removeTree(path.string());
    }
}
} // namespace

std::string save(const std::string& root, const std::string& source) {
    for (const auto* path : {&root, &source}) {
        if ((!path->empty() && path->find_last_of(" \t") == path->size() - 1) ||
            path->find_first_of("\r\n") != std::string::npos || path->find(" ;") != std::string::npos)
            return "This disc path contains characters that cannot be stored in settings.ini.";
    }
    const std::string oldRoot = fe10_setting("game.root", "");
    const std::string oldSource = fe10_setting("game.source", "");
    fe10_setting_set("game.root", root.c_str());
    fe10_setting_set("game.source", source.c_str());
    if (!fe10_settings_save()) {
        fe10_setting_set("game.root", oldRoot.c_str());
        fe10_setting_set("game.source", oldSource.c_str());
        return "Could not save the selected disc. Check the profile folder permissions.";
    }
    removeStaleExtractions(root, oldRoot);
    return {};
}

void discardPrepared(const std::string& root, bool folder) {
    if (folder || root.empty() || root == fe10_setting("game.root", "")) return;
    const fs::path path(root);
    const auto parent = imageDirectory(fe10_user_dir());
    const auto prefix = managedPrefix();
    std::error_code error;
    if (path.parent_path() == parent && path.filename().string().compare(0, prefix.size(), prefix) == 0 &&
        fs::is_directory(fs::symlink_status(parent, error)) &&
        fs::is_directory(fs::symlink_status(path, error))) removeTree(root);
}
} // namespace fe10::disc

/* ---- for the setup pages (setupui.cpp, builds without the launcher) ---- */
std::string fe10_game_stored(const std::string& user) {
    std::string root;
    for (const std::string& r : {std::string(fe10_setting("game.root", "")), user + "/game"})
        if (fe10_game_plays_image(r)) return r;
    if (const auto error = fe10::disc::installed(root); !error.empty()) fprintf(stderr, "fe10-setup: %s\n", error.c_str());
    if (root.empty()) return {};
    warnRevision(root);
    return root + "/files";
}
std::string fe10_game_choose(bool folder, std::string& err) {
    err.clear();
#ifdef __linux__
    (void)folder;
    static const SDL_DialogFileFilter kFilters[] = {
        {"Wii disc images (.wbfs .iso .rvz .wia .ciso .gcz)", "wbfs;iso;rvz;wia;ciso;gcz;nfs;tgc"},
        {"Extracted disc: sys/main.dol", "dol"},
        {"All files", "*"},
    };
    const char* home = getenv("HOME");
    std::string loc = home ? std::string(home) + "/" : std::string();
    fe10_pick_result r = fe10_pick(SDL_FILEDIALOG_OPENFILE,
                                   folder ? "Choose sys/main.dol of your extracted Fire Emblem: Radiant Dawn disc"
                                          : "Choose your Fire Emblem: Radiant Dawn disc image (US, RFEE01)",
                                   kFilters, 3, loc.empty() ? nullptr : loc.c_str(), "Use This Disc");
    if (r.failed) {
        err = "The file chooser could not be opened (xdg-desktop-portal is not running). Put the path of your disc "
              "image into settings.ini ([game] root = /path/to/disc.wbfs) or start the game once with FE10_DISC set.";
        return "";
    }
    std::string out = r.path;
    if (out.size() > 13 && out.compare(out.size() - 13, 13, "/sys/main.dol") == 0) out = out.substr(0, out.size() - 13);
    return out;
#else
    return choose(folder);
#endif
}
bool fe10_game_is_image(const std::string& path) { return !isDir(path); }
std::string fe10_game_check(const std::string& path) {
    if (isDir(path)) return checkTree(findTree(path));
    return fe10_disc_check(path);
}
void fe10_game_remember(const std::string& root, const std::string& source) {
    if (auto error = fe10::disc::save(root, source); !error.empty()) fprintf(stderr, "fe10-setup: %s\n", error.c_str());
}
std::string fe10_game_use(const std::string& path, std::string& files) {
    if (isDir(path)) {
        std::string source, root = findTree(path);
        if (auto error = absolutePath(path, source); !error.empty()) return error;
        if (auto error = absolutePath(root, root); !error.empty()) return error;
        if (auto error = checkTree(root); !error.empty()) return error;
        if (auto error = fe10::disc::save(root, source); !error.empty()) return error;
        fprintf(stderr, "fe10-setup: using the extracted disc in %s\n", root.c_str());
        files = root + "/files";
        return "";
    }
    return fe10_game_play_image(path, files);
}
#endif

#if !defined(FE10_IOS)
/* ---- playing from the disc image, the same on every platform ---- */
bool fe10_game_plays_image(const std::string& root) {
    std::error_code ec;
    if (root.empty() || !std::filesystem::is_regular_file(std::filesystem::u8path(root), ec)) return false;
    const std::string err = fe10_disc_check(root);
    if (!err.empty()) fprintf(stderr, "fe10-setup: %s: %s\n", root.c_str(), err.c_str());
    return err.empty();
}
std::string fe10_game_play_image(const std::string& path, std::string& files) {
    std::string err = fe10_disc_check(path);
    if (!err.empty()) return err;
    std::error_code ec;
    const auto full = std::filesystem::absolute(std::filesystem::u8path(path), ec).lexically_normal().u8string();   /* the working folder changes later */
    std::string p(full.begin(), full.end());   /* char8_t in the launcher's C++20 */
    if (ec) p = path;
    fe10_game_remember(p, p);
    fprintf(stderr, "fe10-setup: playing from the disc image %s\n", p.c_str());
    files = p;
    return "";
}
std::string fe10_game_problem(void) {
    const std::string root = fe10_setting("game.root", "");
    std::error_code ec;
    if (root.empty()) return "";
    if (std::filesystem::is_regular_file(std::filesystem::u8path(root), ec)) return fe10_disc_check(root);
    if (std::filesystem::exists(std::filesystem::u8path(root), ec)) return "";
    return "Your game is no longer at " + root + ". Choose it again, or connect the drive it is on and start the game again.";
}
#endif
