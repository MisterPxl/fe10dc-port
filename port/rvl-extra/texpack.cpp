/* texpack.cpp: adding the player's own HD texture pack (README.md "HD texture packs").

   No texture pack comes with the port. A pack is a folder of replacement textures in Dolphin's
   naming scheme (tex1_<w>x<h>_<hash>[_<tluthash>|_$]_<fmt>.png|.dds, any subfolders), e.g. a
   Dolphin pack for RFEE01 or one made with tools/mods/build_pack.py. The mod layer
   (mods.cpp) loads every folder in the mods folder; a folder without textures/, files/ and
   mod.ini is taken as a texture pack as it is, so a pack folder can also be dropped in by hand.

   fe10_texpack_install(src): copies a pack folder or extracts a .zip into
     <mods dir>/<name>/textures/ (+ a mod.ini), where <name> comes from the folder/ZIP name.
     Copies are APFS clones (cp -c) where the file system allows, so a pack on the same disk
     costs no extra space. Nothing is ever written outside the mods folder.
   fe10_texpack_pick_async(): the "Add texture pack..." entry of the mod menu: asks Folder/ZIP,
     shows the macOS open dialog (osascript), installs on a background thread; the menu polls
     fe10_texpack_poll() and rescans the mods folder when it reports a finished install.
   fe10_texpack_open_mods_dir(): "Open mods folder" (Finder).
   Tests: `fe10_host --fe10-install-texpack <folder or zip>` (installs, prints the result, exits).

   Only libSystem (no Objective-C, no Aurora): the host link stubs unknown external names. */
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
#include <commdlg.h>
#include "winfolder.h"
#include <shellapi.h>
#else
#include <fcntl.h>
#include <spawn.h>
#include <sys/wait.h>
#include <unistd.h>
#endif

#include <atomic>
#include <filesystem>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#include "fe10/mods.h"
#if defined(__linux__)
#include <strings.h>
#include "fe10/filedialog.h"
#endif

#ifndef _WIN32
extern char** environ;
#endif

namespace {
namespace fs = std::filesystem;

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

int run(const std::vector<std::string>& args, std::string* out) {
    if (args.empty()) return -1;
    std::string cmd;
    for (size_t i = 0; i < args.size(); i++) {
        if (i) cmd.push_back(' ');
        cmd += quoteArg(args[i]);
    }
    HANDLE rPipe = nullptr, wPipe = nullptr, nul = nullptr;
    STARTUPINFOA si{};
    si.cb = sizeof(si);
    SECURITY_ATTRIBUTES sa{sizeof(sa), nullptr, TRUE};
    nul = CreateFileA("NUL", GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, &sa, OPEN_EXISTING, 0, nullptr);
    if (out) {
        if (!CreatePipe(&rPipe, &wPipe, &sa, 0)) {
            if (nul != INVALID_HANDLE_VALUE) CloseHandle(nul);
            return -1;
        }
        SetHandleInformation(rPipe, HANDLE_FLAG_INHERIT, 0);
        si.dwFlags = STARTF_USESTDHANDLES;
        si.hStdInput = GetStdHandle(STD_INPUT_HANDLE);
        si.hStdOutput = wPipe;
        si.hStdError = nul != INVALID_HANDLE_VALUE ? nul : wPipe;
    } else if (nul != INVALID_HANDLE_VALUE) {
        si.dwFlags = STARTF_USESTDHANDLES;
        si.hStdInput = GetStdHandle(STD_INPUT_HANDLE);
        si.hStdOutput = nul;
        si.hStdError = nul;
    }
    PROCESS_INFORMATION pi{};
    std::vector<char> cmdBuf(cmd.begin(), cmd.end());
    cmdBuf.push_back('\0');
    BOOL ok = CreateProcessA(nullptr, cmdBuf.data(), nullptr, nullptr, TRUE,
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
    WaitForSingleObject(pi.hProcess, INFINITE);
    DWORD code = 1;
    GetExitCodeProcess(pi.hProcess, &code);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    return (int)code;
}
#else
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
}
#endif

bool isTexName(const std::string& n) {
    if (n.compare(0, 5, "tex1_") != 0) return false;
    size_t dot = n.rfind('.');
    if (dot == std::string::npos) return false;
    std::string e = n.substr(dot);
    for (auto& c : e) c = (char)tolower((unsigned char)c);
    return e == ".png" || e == ".dds";
}
size_t countTextures(const fs::path& root) {
    size_t n = 0;
    std::error_code ec;
    for (fs::recursive_directory_iterator it(root, fs::directory_options::follow_directory_symlink, ec), end;
         !ec && it != end; it.increment(ec))
        if (it->is_regular_file(ec) && isTexName(it->path().filename().string())) n++;
    return n;
}
std::string safeName(std::string s) {
    for (auto& c : s)
        if (c == '/' || c == '\\' || c == ':' || c == '*' || c == '?' || c == '"' || c == '<' || c == '>' || c == '|' ||
            (unsigned char)c < 32)
            c = '_';
    while (!s.empty() && (s[0] == '.' || s[0] == ' ')) s.erase(0, 1);
    return s.empty() ? std::string("texture-pack") : s;
}
bool endsWithCI(const std::string& s, const char* suf) {
    size_t n = strlen(suf);
    if (s.size() < n) return false;
    for (size_t i = 0; i < n; i++)
        if (tolower((unsigned char)s[s.size() - n + i]) != suf[i]) return false;
    return true;
}

std::mutex gMu;
std::string gStatus;
std::atomic<bool> gBusy{false}, gDone{false};
}  // namespace

extern "C" {

/* Returns the number of texture files installed (>0), or 0 with msg set. */
int fe10_texpack_install(const char* srcC, char* msg, size_t msgLen) {
    auto fail = [&](const std::string& m) {
        snprintf(msg, msgLen, "%s", m.c_str());
        return 0;
    };
    std::string src = srcC ? srcC : "";
    while (src.size() > 1 && (src.back() == '/' || src.back() == '\\')) {
        if (src.size() == 3 && src[1] == ':') break;
        src.pop_back();
    }
    std::error_code ec;
    if (src.empty() || !fs::exists(src, ec)) return fail("Not found: " + src);
    std::string mods = fe10_mods_dir();
    fs::create_directories(mods, ec);
    bool zip = !fs::is_directory(src, ec) && endsWithCI(src, ".zip");
    if (!zip && !fs::is_directory(src, ec)) return fail("Choose a folder or a .zip file with the pack's tex1_*.png/.dds files.");
    std::string name = safeName(fs::path(src).filename().string());
    if (zip) name = name.substr(0, name.size() - 4);
    if (name.empty()) name = "texture-pack";
    /* never write into the pack's own folder, never replace an existing mod */
    fs::path dest = fs::path(mods) / name;
    for (int i = 2; fs::exists(dest, ec); i++) dest = fs::path(mods) / (name + "-" + std::to_string(i));
    fs::path tmp = fs::path(mods) / (".installing-" + dest.filename().string());
    fs::remove_all(tmp, ec);
    fs::create_directories(tmp, ec);

    fs::path packRoot;   /* the folder whose content becomes <dest>/textures */
    if (zip) {
        fs::path x = tmp / "unzip";
        fs::create_directories(x, ec);
#ifdef _WIN32
        int uz = run({"tar.exe", "-xf", src, "-C", x.string()}, nullptr);
        if (uz != 0) {
            auto psEsc = [](std::string s) {
                std::string r;
                for (char c : s) { if (c == '\'') r += "''"; else r.push_back(c); }
                return r;
            };
            std::string cmd = "Expand-Archive -LiteralPath '" + psEsc(src) + "' -DestinationPath '" + psEsc(x.string()) + "' -Force";
            uz = run({"powershell.exe", "-NoProfile", "-Command", cmd}, nullptr);
        }
        if (uz != 0) {
            fs::remove_all(tmp, ec);
            return fail("The ZIP file could not be extracted.");
        }
#elif defined(__linux__)
        /* bsdtar (libarchive) or unzip keep UTF-8 names (one battle-models folder needs that) */
        if (run({"bsdtar", "-xf", src, "-C", x.string()}, nullptr) != 0 &&
            run({"unzip", "-q", "-o", src, "-d", x.string()}, nullptr) != 0 &&
            run({"python3", "-m", "zipfile", "-e", src, x.string()}, nullptr) != 0) {
            fs::remove_all(tmp, ec);
            return fail("The ZIP file could not be extracted (install unzip or bsdtar).");
        }
#else
        if (run({"/usr/bin/ditto", "-x", "-k", src, x.string()}, nullptr) != 0) {
            fs::remove_all(tmp, ec);
            return fail("The ZIP file could not be extracted.");
        }
#endif
        fs::remove_all(x / "__MACOSX", ec);
        packRoot = x;
        /* a ZIP usually holds one top folder: use it */
        for (;;) {
            std::vector<fs::path> ents;
            for (auto& e : fs::directory_iterator(packRoot, ec))
                if (e.path().filename().string()[0] != '.') ents.push_back(e.path());
            if (ents.size() != 1 || !fs::is_directory(ents[0], ec) || ents[0].filename() == "textures") break;
            packRoot = ents[0];
        }
    } else {
        packRoot = src;
    }
    /* a mod-style pack (textures/ inside) keeps its layout; a plain Dolphin-style pack goes to textures/ */
    bool modStyle = fs::is_directory(packRoot / "textures", ec);
    size_t n = countTextures(packRoot);
    if (n == 0) {
        fs::remove_all(tmp, ec);
        return fail("No replacement textures (tex1_*.png or tex1_*.dds) found in " + src + ".");
    }
    fs::path stage = tmp / "mod";
    int rc;
    if (zip) {
        fs::create_directories(stage, ec);
        fs::rename(packRoot, modStyle ? stage / "tmp" : stage / "textures", ec);
        if (modStyle) {   /* move the extracted mod's own folders up */
            for (auto& e : fs::directory_iterator(stage / "tmp", ec)) fs::rename(e.path(), stage / e.path().filename(), ec);
            fs::remove_all(stage / "tmp", ec);
        }
        rc = ec ? 1 : 0;
    } else if (modStyle) {
#ifdef _WIN32
        fs::create_directories(stage, ec);
        fs::copy(packRoot, stage, fs::copy_options::recursive | fs::copy_options::overwrite_existing, ec);
        rc = ec ? 1 : 0;
#else
        rc = run({"/bin/cp", "-cRL", packRoot.string(), stage.string()}, nullptr);
        if (rc != 0) rc = run({"/bin/cp", "-RL", packRoot.string(), stage.string()}, nullptr);
#endif
    } else {
        fs::create_directories(stage, ec);
#ifdef _WIN32
        fs::create_directories(stage / "textures", ec);
        fs::copy(packRoot, stage / "textures", fs::copy_options::recursive | fs::copy_options::overwrite_existing, ec);
        rc = ec ? 1 : 0;
#else
        rc = run({"/bin/cp", "-cRL", packRoot.string(), (stage / "textures").string()}, nullptr);
        if (rc != 0) rc = run({"/bin/cp", "-RL", packRoot.string(), (stage / "textures").string()}, nullptr);
#endif
    }
    if (rc != 0 || !fs::is_directory(stage, ec)) {
        fs::remove_all(tmp, ec);
        return fail("Copying the pack failed (disk full?).");
    }
    if (!fs::exists(stage / "mod.ini", ec)) {
        if (FILE* f = fopen((stage / "mod.ini").string().c_str(), "w")) {
            fprintf(f, "[mod]\nname = %s\ndescription = HD texture pack added from %s (%zu textures)\ndefault = on\n",
                    dest.filename().string().c_str(), fs::path(src).filename().string().c_str(), n);
            fclose(f);
        }
    }
    fs::rename(stage, dest, ec);
    fs::remove_all(tmp, ec);
    if (ec) return fail("Could not move the pack into " + dest.string() + ".");
    snprintf(msg, msgLen, "Added \"%s\": %zu textures.", dest.filename().string().c_str(), n);
    return (int)(n > 0x7fffffff ? 0x7fffffff : n);
}

void fe10_texpack_open_mods_dir(void) {
    std::error_code ec;
    fs::create_directories(fe10_mods_dir(), ec);
#ifdef _WIN32
    std::string dir = fe10_mods_dir();
    std::thread([dir] {
        HMODULE sh = LoadLibraryA("shell32.dll");
        if (!sh) return;
        using ShellExecFn = HINSTANCE(WINAPI*)(HWND, LPCSTR, LPCSTR, LPCSTR, LPCSTR, INT);
        auto pExec = (ShellExecFn)GetProcAddress(sh, "ShellExecuteA");
        if (pExec) pExec(nullptr, "open", dir.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
    }).detach();
#elif defined(__linux__)
    std::thread([] { run({"xdg-open", fe10_mods_dir()}, nullptr); }).detach();
#else
    std::thread([] { run({"/usr/bin/open", fe10_mods_dir()}, nullptr); }).detach();
#endif
}

/* the mod menu's "Add texture pack...": dialog + install on a worker thread */
void fe10_texpack_pick_async(void) {
    if (gBusy.exchange(true)) return;
    {
        std::lock_guard lk{gMu};
        gStatus = "Choose a texture pack...";
    }
    std::thread([] {
        std::string out;
        int rc = 0;
#ifdef _WIN32
        int choice = MessageBoxA(
            nullptr,
            "Add an HD texture pack (tex1_*.png / .dds, Dolphin format, for Fire Emblem: Radiant Dawn RFEE01).\n"
            "It is copied into the mods folder.\n\n"
            "Yes: Choose a Folder\n"
            "No: Choose a .zip File\n"
            "Cancel: Cancel",
            "Radiant Dawn",
            MB_YESNOCANCEL | MB_ICONINFORMATION);
        if (choice == IDYES) {
            out = fe10_win_pick_folder("Choose the texture pack folder");
        } else if (choice == IDNO) {
            HMODULE cd = LoadLibraryA("comdlg32.dll");
            if (cd) {
                using OpenFn = BOOL(WINAPI*)(LPOPENFILENAMEA);
                auto pOpen = (OpenFn)GetProcAddress(cd, "GetOpenFileNameA");
                if (pOpen) {
                    char file[MAX_PATH] = "";
                    OPENFILENAMEA ofn{};
                    ofn.lStructSize = sizeof(ofn);
                    ofn.lpstrFilter = "ZIP Archives (*.zip)\0*.zip\0All Files (*.*)\0*.*\0";
                    ofn.lpstrFile = file;
                    ofn.nMaxFile = sizeof(file);
                    ofn.lpstrTitle = "Choose the texture pack ZIP file";
                    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
                    if (pOpen(&ofn)) out = file;
                }
            }
        } else {
            rc = 1;
        }
#elif defined(__linux__)
        /* the desktop's file chooser (fe10/filedialog.h): a ZIP file, or any file inside the pack's
           folder (its folder is taken) */
        static const SDL_DialogFileFilter kFilters[] = {
            {"Texture pack ZIP file", "zip"},
            {"Texture pack folder: pick any file in it", "png;dds;ini;txt"},
            {"All files", "*"},
        };
        fe10_pick_result r = fe10_pick(SDL_FILEDIALOG_OPENFILE,
                                       "Add an HD texture pack (Dolphin format, RFEE01): a .zip file, or any file inside the pack's folder",
                                       kFilters, 3, nullptr, "Add Pack");
        out = r.path;
        if (!out.empty() && !(out.size() > 4 && strcasecmp(out.c_str() + out.size() - 4, ".zip") == 0))
            out = fs::path(out).parent_path().string();
        rc = out.empty() ? 1 : 0;
        if (r.failed) fprintf(stderr, "fe10: texture pack: no file chooser (xdg-desktop-portal); copy the pack into %s\n", fe10_mods_dir());
#else
        rc = run({"/usr/bin/osascript", "-e",
                      "set k to button returned of (display dialog \"Add an HD texture pack: a folder or a .zip file with "
                      "replacement textures (tex1_*.png / .dds, Dolphin format, for Fire Emblem: Radiant Dawn RFEE01). "
                      "It is copied into the mods folder.\" buttons {\"Cancel\", \"ZIP File...\", \"Folder...\"} "
                      "default button \"Folder...\" with title \"Radiant Dawn\")\n"
                      "if k is \"Folder...\" then\n"
                      "  return POSIX path of (choose folder with prompt \"Choose the texture pack folder:\")\n"
                      "else\n"
                      "  return POSIX path of (choose file with prompt \"Choose the texture pack ZIP file:\" of type {\"zip\", \"public.zip-archive\"})\n"
                      "end if"},
                     &out);
        while (!out.empty() && (out.back() == '\n' || out.back() == '\r')) out.pop_back();
#endif
        std::string status;
        if (rc != 0 || out.empty()) {
            status = "";
        } else {
            char msg[1024];
            {
                std::lock_guard lk{gMu};
                gStatus = "Copying the texture pack...";
            }
            fe10_texpack_install(out.c_str(), msg, sizeof msg);
            status = msg;
        }
        {
            std::lock_guard lk{gMu};
            gStatus = status;
        }
        gDone = true;
        gBusy = false;
    }).detach();
}

/* 1 once after an install attempt finished (the caller rescans the mods folder); status text in buf */
int fe10_texpack_poll(char* buf, size_t n) {
    {
        std::lock_guard lk{gMu};
        snprintf(buf, n, "%s", gStatus.c_str());
    }
    return gDone.exchange(false) ? 1 : 0;
}
int fe10_texpack_busy(void) { return gBusy.load() ? 1 : 0; }

/* host_main.cpp: fe10_host --fe10-install-texpack <src> (tests, scripts) */
int fe10_texpack_main(int argc, char** argv) {
    if (argc < 3) {
        fprintf(stderr, "usage: fe10_host --fe10-install-texpack <pack folder or .zip>\n");
        return 2;
    }
    char msg[1024];
    int n = fe10_texpack_install(argv[2], msg, sizeof msg);
    printf("%s\n", msg);
    return n > 0 ? 0 : 1;
}

}  // extern "C"
