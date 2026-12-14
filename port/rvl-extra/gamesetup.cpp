/* gamesetup.cpp: where Radiant Dawn.app finds the game files (docs/port/MAC_APP.md).

   The app ships without any game data. On the first start it asks for the player's own copy
   of Fire Emblem: Radiant Dawn (US, game ID RFEE01, revision 0 or 1):
     - a disc image (.wbfs, .iso, .rvz, .wia, .ciso, .gcz, ...): checked with `dtk disc info`,
       then extracted with `dtk disc extract` into <user dir>/game (about 2.9 GB), or
     - an already extracted disc (a folder with files/ and sys/, e.g. Dolphin's "Extract Entire
       Disc" or "Data Partition -> Extract Entire Partition"): used where it is, not copied.
   The folder is remembered in settings.ini ([game] root = ..., source = ...). Every tree is
   checked before use: sys/boot.bin starts with RFEE01, sys/fst.bin and files/ exist, and
   sys/main.dol has the SHA-1 of the corresponding US executable.

   Non-interactive (tests): FE10_DISC=<image or folder> replaces the dialogs; errors go to
   stderr and the process exits. Automated runs (FE10_OFFSCREEN, FE10_BOT, ...) never show a
   dialog either.

   port/ui/prelaunch.cpp drives the interactive desktop flow. The native dialogs
   below remain available to builds without Aurora. */
#include "fe10/prelaunch.hpp"

#if (defined(__APPLE__) && !defined(FE10_IOS)) || defined(_WIN32)
#include <stdio.h>
#include <string>

namespace {
constexpr char kGameId[] = "RFEE01";
constexpr const char* kDolSha1[] = {
    "1accc9a2d2dfaa00ba7aed41b53823876e328eb0",  // US Rev 0
    "d1b8deabfec5a96bf38945665ffe203867612c1c",  // US Rev 1
};
constexpr double kNeedBytes = 3.2e9;  // extracted disc + margin

bool isDir(const std::string& p);
bool isFile(const std::string& p);
std::string sha1File(const std::string& path);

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

std::string checkTree(const std::string& root, int expectedRevision = -1) {
    const std::string sys = root + "/sys";
    if (!isDir(root + "/files") || !isFile(sys + "/boot.bin") || !isFile(sys + "/fst.bin") || !isFile(sys + "/main.dol"))
        return "The folder does not look like an extracted Wii disc (it needs files/ and sys/ with boot.bin, fst.bin and main.dol).";
    char header[8];
    FILE* f = fopen((sys + "/boot.bin").c_str(), "rb");
    if (!f) return "Could not open sys/boot.bin.";
    const auto count = fread(header, 1, sizeof(header), f);
    fclose(f);
    if (count != sizeof(header)) return "Could not read the disc header in sys/boot.bin.";
    const std::string id(header, 6);
    if (id != kGameId)
        return "This is " + regionText(id) + ". Only the US version of Fire Emblem: Radiant Dawn (RFEE01) is supported.";
    const int revision = static_cast<unsigned char>(header[7]);
    if (revision > 1) return "Only RFEE01 revisions 0 and 1 are supported.";
    if (expectedRevision >= 0 && revision != expectedRevision)
        return "The extracted revision does not match the disc image.";
    const auto hash = sha1File(sys + "/main.dol");
    if (hash.empty()) return "Could not verify sys/main.dol. Check that the file is readable.";
    if (hash != kDolSha1[revision])
        return "sys/main.dol does not match RFEE01 revision " + std::to_string(revision) + " (SHA-1 " + hash + ").";
    return "";
}
}  // namespace
#endif

#if defined(__APPLE__) && !defined(FE10_IOS)
#include <CommonCrypto/CommonDigest.h>
#include <CoreFoundation/CoreFoundation.h>
#include <errno.h>
#include <fcntl.h>
#include <spawn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mount.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

#include <memory>
#include <string>
#include <vector>

#include "fe10/mods.h"

extern char** environ;

namespace {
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

/* argv[0] is looked up in PATH when it has no '/'. Returns the exit status (-1: could not
   start). out: the child's stdout (stderr goes to /dev/null then). */
int run(const std::vector<std::string>& args, std::string* out, const std::function<void()>& poll = {}, int intervalMs = 500) {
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
        const auto result = waitpid(pid, &st, poll ? WNOHANG : 0);
        if (result > 0) break;
        if (result < 0) {
            if (errno == EINTR) continue;
            return -1;
        }
        poll();
        usleep(intervalMs * 1000);
    }
    return WIFEXITED(st) ? WEXITSTATUS(st) : -1;
}

std::string sha1File(const std::string& path) {
    FILE* f = fopen(path.c_str(), "rb");
    if (!f) return "";
    CC_SHA1_CTX c;
    CC_SHA1_Init(&c);
    std::vector<unsigned char> buf(1 << 16);
    size_t n;
    while ((n = fread(buf.data(), 1, buf.size(), f)) > 0) CC_SHA1_Update(&c, buf.data(), (CC_LONG)n);
    fclose(f);
    unsigned char d[CC_SHA1_DIGEST_LENGTH];
    CC_SHA1_Final(d, &c);
    char hex[CC_SHA1_DIGEST_LENGTH * 2 + 1];
    for (int i = 0; i < CC_SHA1_DIGEST_LENGTH; i++) snprintf(hex + i * 2, 3, "%02x", d[i]);
    return hex;
}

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

std::string findDtk(const std::string& exeDir) {
    if (const char* e = getenv("FE10_DTK"); e && *e) return e;
    for (std::string c : {exeDir + "/../Helpers/dtk", exeDir + "/dtk"})
        if (access(c.c_str(), X_OK) == 0) return c;
    return "dtk";   /* PATH */
}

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

struct Notice {   /* a "please wait" note while dtk extracts */
    CFUserNotificationRef n = nullptr;
    Notice(const std::string& title, const std::string& msg) {
        const void* k[] = {kCFUserNotificationAlertHeaderKey, kCFUserNotificationAlertMessageKey};
        CFStringRef t = cf(title), m = cf(msg);
        const void* v[] = {t, m};
        CFDictionaryRef d = CFDictionaryCreate(nullptr, k, v, 2, &kCFTypeDictionaryKeyCallBacks, &kCFTypeDictionaryValueCallBacks);
        SInt32 err = 0;
        n = CFUserNotificationCreate(nullptr, 0, kCFUserNotificationNoteAlertLevel | kCFUserNotificationNoDefaultButtonFlag, &err, d);
        CFRelease(d);
        CFRelease(t);
        CFRelease(m);
    }
    ~Notice() {
        if (n) {
            CFUserNotificationCancel(n);
            CFRelease(n);
        }
    }
};

void removeTree(const std::string& p) {
    if (isDir(p)) run({"/bin/rm", "-rf", p}, nullptr);
}

/* Image -> <user>/game. Returns "" or an error text. */
std::string extractImage(const std::string& image, const std::string& user, const std::string& dtk,
                         const std::function<void()>& poll = {}, bool ui = false) {
    std::string info;
    int rc = run({dtk, "disc", "info", image}, &info);
    if (rc == -1)
        return "The disc tool (dtk) could not be started. It is normally inside the app (Contents/Helpers/dtk); "
               "rebuild the app with tools/macos/make_app.sh.";
    if (rc != 0) return "This file could not be read as a Wii disc image.";
    int revision;
    if (auto error = checkImage(info, revision); !error.empty()) return error;
    struct statfs fs;
    if (statfs(user.c_str(), &fs) == 0 && (double)fs.f_bavail * fs.f_bsize < kNeedBytes)
        return "Not enough free disk space: the game files need about 3 GB in " + user + ".";
    std::string part = user + "/game.partial", dest = user + "/game";
    removeTree(part);
    fprintf(stderr, "fe10-setup: extracting %s -> %s\n", image.c_str(), dest.c_str());
    {
        std::unique_ptr<Notice> note;
        if (ui)
            note.reset(new Notice("Radiant Dawn: first start",
                                  "Extracting the game files from your disc (about 3 GB).\n"
                                  "This takes a minute or two; the game starts by itself when it is done."));
        rc = run({dtk, "disc", "extract", "-q", image, part}, nullptr, poll);
    }
    if (rc != 0) {
        removeTree(part);
        return "Extracting the disc failed (dtk exit code " + std::to_string(rc) + ").";
    }
    std::string err = checkTree(part, revision);
    if (!err.empty()) {
        removeTree(part);
        return err;
    }
    removeTree(dest);
    if (rename(part.c_str(), dest.c_str()) != 0) return "Could not move the extracted files to " + dest + ".";
    return "";
}

void remember(const std::string& root, const std::string& source) {
    fe10_setting_set("game.root", root.c_str());
    fe10_setting_set("game.source", source.c_str());
    fe10_settings_save();
}
}  // namespace

/* host_main.cpp appBundleSetup: the files/ folder to run from. Exits when the player cancels
   or (non-interactive) when the given disc does not work. */
extern "C" const char* fe10_game_setup(const char* userDir, const char* exeDir) {
    static std::string files;
    std::string user = userDir, dtk = findDtk(exeDir);
    /* 1. the remembered tree, 2. a tree extracted earlier into the user folder */
    std::string root = fe10_setting("game.root", "");
    const char* disc = getenv("FE10_DISC");
    if (!disc || !*disc) {
        for (const std::string& r : {root, user + "/game"}) {
            if (!r.empty() && checkTree(r).empty()) {
                if (r != root) remember(r, fe10_setting("game.source", ""));
                files = r + "/files";
                return files.c_str();
            }
        }
    }
    bool ui = (!disc || !*disc) && !automated();
    if (!ui && (!disc || !*disc)) {
        fprintf(stderr, "fe10-setup: no game files configured; set FE10_DISC=<RFEE01 disc image or extracted folder> "
                        "or start the app normally to choose them\n");
        exit(1);
    }
    std::string msg =
        "Radiant Dawn needs your own copy of Fire Emblem: Radiant Dawn for the Wii "
        "(US version, game ID RFEE01, revision 0 or 1). No game data comes with this app.\n\n"
        "Choose a disc image (.wbfs, .iso, .rvz, ...) made from your disc, or a folder with "
        "the extracted disc (files and sys). A disc image is extracted once to\n" + user + "/game.";
    for (;;) {
        std::string src;
        bool folder = false;
        if (ui) {
            int b = alert("Welcome to Radiant Dawn", msg, "Choose Disc Image…", "Quit", "Choose Extracted Folder…");
            if (b == 1 || b < 0) exit(0);
            folder = b == 2;
            src = choose(folder);
            if (src.empty()) continue;
        } else {
            src = disc;
            folder = isDir(src);
        }
        std::string err;
        if (folder || isDir(src)) {
            std::string r = findTree(src);
            err = checkTree(r);
            if (err.empty()) {
                remember(r, src);
                fprintf(stderr, "fe10-setup: using the extracted disc in %s\n", r.c_str());
                files = r + "/files";
                return files.c_str();
            }
        } else {
            err = extractImage(src, user, dtk, {}, ui);
            if (err.empty()) {
                remember(user + "/game", src);
                files = user + "/game/files";
                return files.c_str();
            }
        }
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
#include <shlobj.h>
#include <bcrypt.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include <filesystem>
#include <string>
#include <vector>

#include "fe10/mods.h"

namespace {
namespace fs = std::filesystem;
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

int run(const std::vector<std::string>& args, std::string* out, const std::function<void()>& poll = {}, int intervalMs = 500) {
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
    while (WaitForSingleObject(pi.hProcess, poll ? intervalMs : INFINITE) == WAIT_TIMEOUT) poll();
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
    while ((n = fread(buf.data(), 1, buf.size(), f)) > 0) pData(hash, buf.data(), (ULONG)n, 0);
    fclose(f);
    unsigned char d[20]{};
    NTSTATUS st = pFinish(hash, d, sizeof d, 0);
    pDestroy(hash);
    pClose(alg, 0);
    if (st < 0) return "";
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

std::string findDtk(const std::string& exeDir) {
    if (const char* e = getenv("FE10_DTK"); e && *e) return e;
    for (std::string c : {exeDir + "/dtk.exe", exeDir + "/../Helpers/dtk.exe", exeDir + "/dtk"})
        if (isFile(c)) return c;
    return "dtk.exe";
}

std::string choose(bool folder) {
    if (folder) {
        HMODULE sh = LoadLibraryA("shell32.dll");
        HMODULE ole = LoadLibraryA("ole32.dll");
        if (!sh) return "";
        using BrowseFn = PIDLIST_ABSOLUTE(WINAPI*)(LPBROWSEINFOA);
        using PathFn = BOOL(WINAPI*)(PCIDLIST_ABSOLUTE, LPSTR);
        using FreeFn = void(WINAPI*)(LPVOID);
        auto pBrowse = (BrowseFn)GetProcAddress(sh, "SHBrowseForFolderA");
        auto pPath = (PathFn)GetProcAddress(sh, "SHGetPathFromIDListA");
        auto pFree = ole ? (FreeFn)GetProcAddress(ole, "CoTaskMemFree") : nullptr;
        if (!pBrowse || !pPath) return "";
        BROWSEINFOA bi{};
        bi.lpszTitle = "Choose the extracted Radiant Dawn disc (the folder with files and sys):";
        bi.ulFlags = BIF_RETURNONLYFSDIRS | BIF_NEWDIALOGSTYLE;
        PIDLIST_ABSOLUTE pidl = pBrowse(&bi);
        if (!pidl) return "";
        char path[MAX_PATH] = "";
        BOOL ok = pPath(pidl, path);
        if (pFree) pFree(pidl);
        return ok ? std::string(path) : std::string();
    }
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

void removeTree(const std::string& p) {
    std::error_code ec;
    fs::remove_all(p, ec);
}

std::string extractImage(const std::string& image, const std::string& user, const std::string& dtk,
                         const std::function<void()>& poll = {}) {
    std::string info;
    int rc = run({dtk, "disc", "info", image}, &info);
    if (rc == -1)
        return "The disc tool (dtk.exe) could not be started. Place dtk.exe next to fe10_host.exe or set FE10_DTK.";
    if (rc != 0) return "This file could not be read as a Wii disc image.";
    int revision;
    if (auto error = checkImage(info, revision); !error.empty()) return error;
    ULARGE_INTEGER avail{};
    if (GetDiskFreeSpaceExA(user.c_str(), &avail, nullptr, nullptr) && (double)avail.QuadPart < kNeedBytes)
        return "Not enough free disk space: the game files need about 3 GB in " + user + ".";
    std::string part = user + "/game.partial", dest = user + "/game";
    removeTree(part);
    fprintf(stderr, "fe10-setup: extracting %s -> %s\n", image.c_str(), dest.c_str());
    rc = run({dtk, "disc", "extract", "-q", image, part}, nullptr, poll);
    if (rc != 0) {
        removeTree(part);
        return "Extracting the disc failed (dtk exit code " + std::to_string(rc) + ").";
    }
    std::string err = checkTree(part, revision);
    if (!err.empty()) {
        removeTree(part);
        return err;
    }
    removeTree(dest);
    if (!MoveFileExA(part.c_str(), dest.c_str(), MOVEFILE_REPLACE_EXISTING))
        return "Could not move the extracted files to " + dest + ".";
    return "";
}

void remember(const std::string& root, const std::string& source) {
    fe10_setting_set("game.root", root.c_str());
    fe10_setting_set("game.source", source.c_str());
    fe10_settings_save();
}
}  // namespace

extern "C" const char* fe10_game_setup(const char* userDir, const char* exeDir) {
    static std::string files;
    std::string user = userDir ? userDir : fe10_user_dir();
    std::string dtk = findDtk(exeDir ? exeDir : ".");
    std::string root = fe10_setting("game.root", "");
    const char* disc = getenv("FE10_DISC");
    if (!disc || !*disc) {
        for (const std::string& r : {root, user + "/game"}) {
            if (!r.empty() && checkTree(r).empty()) {
                if (r != root) remember(r, fe10_setting("game.source", ""));
                files = r + "/files";
                return files.c_str();
            }
        }
    }
    bool ui = (!disc || !*disc) && !automated();
    if (!ui && (!disc || !*disc)) {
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
        "A disc image is extracted once to:\n" + user + "\\game";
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
        std::string err;
        if (folder || isDir(src)) {
            std::string r = findTree(src);
            err = checkTree(r);
            if (err.empty()) {
                remember(r, src);
                fprintf(stderr, "fe10-setup: using the extracted disc in %s\n", r.c_str());
                files = r + "/files";
                return files.c_str();
            }
        } else {
            err = extractImage(src, user, dtk);
            if (err.empty()) {
                remember(user + "/game", src);
                files = user + "/game/files";
                return files.c_str();
            }
        }
        fprintf(stderr, "fe10-setup: %s: %s\n", src.c_str(), err.c_str());
        if (!ui) exit(1);
        if (MessageBoxA(nullptr, err.c_str(), "This copy cannot be used", MB_RETRYCANCEL | MB_ICONERROR) != IDRETRY)
            exit(0);
    }
}
#endif

#if (defined(__APPLE__) && !defined(FE10_IOS)) || defined(_WIN32)
namespace fe10::disc {
// Reuse the platform's argument quoting and wait for the game to release
// the profile before exposing save imports and mod changes again.
int runSession(const std::string& executable, const std::string& files, const std::function<void()>& poll) {
    return run({executable, "--fe10-game-session", files}, nullptr, poll, 50);
}

bool interactive() {
    const char* disc = getenv("FE10_DISC");
    return (!disc || !*disc) && !automated();
}

std::string installed(std::string& root) {
    root.clear();
    std::string error;
    const std::string saved = fe10_setting("game.root", "");
    for (const auto& candidate : {saved, std::string(fe10_user_dir()) + "/game"}) {
        if (candidate.empty() || !isDir(candidate)) continue;
        error = checkTree(candidate);
        if (error.empty()) {
            root = candidate;
            if (root != saved) remember(root, fe10_setting("game.source", ""));
            break;
        }
    }
    return error;
}

std::string prepare(std::string& source, bool folder, const std::string& exeDir, std::string& root,
                    const std::function<void()>& poll) {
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
    if (folder) {
        root = findTree(source);
        return checkTree(root);
    }
    std::string user = fe10_user_dir();
    root = user + "/game";
    return extractImage(source, user, findDtk(exeDir), poll);
}

void save(const std::string& root, const std::string& source) {
    remember(root, source);
}
} // namespace fe10::disc
#endif
