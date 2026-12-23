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
                                  "import:PATH:FROM:TO" (FROM 0 = all) directly
     FE10_SAVES_NO_RESTART=1      after an import print "fe10-saves: restart" and exit(0)
                                  also "por_import:PATH", "ask_por_import", "por_remove": the Path of
                                  Radiance save (card_host.cpp, docs/port/POR_TRANSFER.md) */
#include "fe10/gamemenu.h"
#include "fe10/mods.h"

#include <imgui.h>

#include <algorithm>
#include <atomic>
#include <cerrno>
#include <csignal>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <functional>
#include <mutex>
#include <string>
#include <sys/stat.h>
#include <thread>
#include <vector>

#if defined(_WIN32)
#include <direct.h>
#include <filesystem>
#include <io.h>
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <bcrypt.h>
#include <commdlg.h>
#include <shellapi.h>
#else
#include <fcntl.h>
#include <spawn.h>
#include <sys/wait.h>
#include <unistd.h>
#endif

#if defined(__APPLE__)
#include <CommonCrypto/CommonCryptor.h>
#include <CoreFoundation/CoreFoundation.h>   /* CFUserNotification (macOS only) */
#include <crt_externs.h>
#include <mach-o/dyld.h>
#endif
#if defined(__linux__)
#include <dlfcn.h>
#include <SDL3/SDL_messagebox.h>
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
extern "C" int fe10_nand_busy(void);
extern "C" int fe10_nand_backup(const char* why, char* out, int size);
extern "C" int fe10_por_import(const char* src, char* msg, int size);   /* card_host.cpp */
extern "C" int fe10_por_info(char* text, int size);
extern "C" int fe10_por_probe(const char* path);
extern "C" int fe10_por_remove(void);
#ifndef _WIN32
extern char** environ;
#endif

namespace {
constexpr size_t kSys = 0x4000, kSlot = 0x18000, kDat = 0x124000, kBanner = 0xF0A0;
constexpr size_t kRd = 0x40 + 2 * kSlot;   /* .rdsave */
const char* kDatName = "FE10_US.dat";
const char* kBannerName = "banner.bin";

/* ------------------------------------------------------------------ format */

uint32_t crc32(const uint8_t* p, size_t n, uint32_t skipAt = UINT32_MAX) {
    static uint32_t t[256];
    if (!t[1])
        for (uint32_t i = 0; i < 256; i++) {
            uint32_t c = i;
            for (int k = 0; k < 8; k++) c = c & 1 ? 0xEDB88320u ^ (c >> 1) : c >> 1;
            t[i] = c;
        }
    uint32_t c = 0xFFFFFFFFu;
    for (size_t i = 0; i < n; i++) {
        uint8_t b = (i >= skipAt && i < (size_t)skipAt + 4) ? 0 : p[i];
        c = t[(c ^ b) & 0xFF] ^ (c >> 8);
    }
    return c ^ 0xFFFFFFFFu;
}
uint32_t be32(const uint8_t* p) { return (uint32_t)p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3]; }
uint64_t be64(const uint8_t* p) { return (uint64_t)be32(p) << 32 | be32(p + 4); }
void put32(uint8_t* p, uint32_t v) { p[0] = v >> 24, p[1] = v >> 16, p[2] = v >> 8, p[3] = v; }

/* block with its CRC at +0x18 over the whole block */
bool blockOk(const uint8_t* b, size_t n, const char* magic) {
    return memcmp(b, magic, 8) == 0 && crc32(b, n, 0x18) == be32(b + 0x18);
}
void blockFix(uint8_t* b, size_t n) { put32(b + 0x18, crc32(b, n, 0x18)); }
bool slotOk(const uint8_t* b) { return blockOk(b, kSlot, "FE10ADAT"); }
bool slotEmpty(const uint8_t* b) {
    for (size_t i = 0; i < 0x60; i++)
        if (b[i] != 0xFF) return false;
    return true;
}

std::string chapterName(int c) {
    char b[32];
    if (c == 1) return "Prologue";
    if (c >= 2 && c <= 10) return snprintf(b, sizeof b, "1-%d", c - 1), b;
    if (c == 11) return "1-E";
    if (c == 12) return "2-P";
    if (c >= 13 && c <= 15) return snprintf(b, sizeof b, "2-%d", c - 12), b;
    if (c == 16) return "2-E";
    if (c == 17) return "3-P";
    if (c >= 18 && c <= 30) return snprintf(b, sizeof b, "3-%d", c - 17), b;
    if (c == 31) return "3-E";
    if (c >= 32 && c <= 34) return "4-P";
    if (c >= 35 && c <= 49) return snprintf(b, sizeof b, "4-%d", (c - 35) / 3 + 1), b;
    if (c >= 50 && c <= 54) return snprintf(b, sizeof b, "4-E-%d", c - 49), b;
    if (c == 55) return "Endgame";
    return snprintf(b, sizeof b, "chapter %d", c), b;
}
const char* diffName(int d) { return d == 0 ? "Easy" : d == 1 ? "Normal" : d == 2 ? "Hard" : "?"; }

/* "1-4, Normal, 3:12 h" (+ ", Battle Save 1-5 turn 3") */
std::string slotText(const uint8_t* save, const uint8_t* susp) {
    std::string s;
    char b[96];
    bool hs = save && slotOk(save), hb = susp && slotOk(susp);
    if (hs) {
        uint64_t secs = be64(save + 0x28) / 60750000ull;
        snprintf(b, sizeof b, "%s, %s, %llu:%02llu h", chapterName(save[0x36]).c_str(), diffName(save[0x35]),
                 (unsigned long long)(secs / 3600), (unsigned long long)(secs / 60 % 60));
        s = b;
    }
    if (hb) {
        unsigned turn = (unsigned)(susp[0x38] << 8 | susp[0x39]);
        if (hs && susp[0x36] == save[0x36]) snprintf(b, sizeof b, " + Battle Save, turn %u", turn);
        else snprintf(b, sizeof b, "%sBattle Save %s, turn %u", hs ? " + " : "", chapterName(susp[0x36]).c_str(), turn);
        s += b;
    }
    if (s.empty()) s = (save && !slotEmpty(save)) || (susp && !slotEmpty(susp)) ? "damaged" : "empty";
    return s;
}

/* a set of saves read from somewhere: a whole FE10_US.dat (+ banner) or one .rdsave slot */
struct Source {
    std::string err;                 /* why it cannot be used */
    std::string what;                /* "Dolphin / Wii save data" ... */
    std::vector<uint8_t> dat;        /* whole FE10_US.dat (kDat) or empty */
    std::vector<uint8_t> banner;     /* banner.bin or empty */
    int rdSlot = -1;                 /* .rdsave: the slot it was exported from */
    std::vector<uint8_t> rdSave, rdSusp;
    bool full() const { return !dat.empty(); }
    const uint8_t* save(int i) const { return full() ? dat.data() + kSys + i * kSlot : rdSave.data(); }
    const uint8_t* susp(int i) const { return full() ? dat.data() + kSys + (6 + i) * kSlot : rdSusp.data(); }
    bool has(int i) const { return slotOk(save(i)) || slotOk(susp(i)); }
};

bool readFile(const std::string& p, std::vector<uint8_t>& out, size_t max = 64u << 20) {
    FILE* f = fopen(p.c_str(), "rb");
    if (!f) return false;
    out.clear();
    uint8_t buf[1 << 16];
    size_t n;
    while ((n = fread(buf, 1, sizeof buf, f)) > 0 && out.size() <= max) out.insert(out.end(), buf, buf + n);
    fclose(f);
    return out.size() <= max;
}
/* write through name.fe10tmp + rename (a crash never leaves half a save) */
bool writeFile(const std::string& p, const uint8_t* d, size_t n) {
    std::string tmp = p + ".fe10tmp";
    FILE* f = fopen(tmp.c_str(), "wb");
    if (!f) return false;
    bool ok = fwrite(d, 1, n, f) == n;
#ifdef _WIN32
    ok &= fflush(f) == 0 && _commit(_fileno(f)) == 0;
    ok &= fclose(f) == 0;
    if (!ok || !MoveFileExA(tmp.c_str(), p.c_str(), MOVEFILE_REPLACE_EXISTING)) {
        remove(tmp.c_str());
        return false;
    }
#else
    ok &= fflush(f) == 0 && fsync(fileno(f)) == 0;
    ok &= fclose(f) == 0;
    if (!ok || rename(tmp.c_str(), p.c_str()) != 0) {
        remove(tmp.c_str());
        return false;
    }
#endif
    return true;
}
void makeDir(const std::string& p) {
#ifdef _WIN32
    std::error_code ec;
    std::filesystem::create_directories(p, ec);
#else
    mkdir(p.c_str(), 0755);
#endif
}
bool isDir(const std::string& p) {
    struct stat st;
    return stat(p.c_str(), &st) == 0 && S_ISDIR(st.st_mode);
}
bool isFile(const std::string& p) {
    struct stat st;
    return stat(p.c_str(), &st) == 0 && S_ISREG(st.st_mode);
}
std::string dirOf(const std::string& p) {
    size_t k = p.find_last_of("/\\");
    return k == std::string::npos ? "." : k == 0 ? "/" : p.substr(0, k);
}
std::string baseOf(const std::string& p) {
    size_t k = p.find_last_of("/\\");
    return k == std::string::npos ? p : p.substr(k + 1);
}
std::string lower(std::string s) {
    for (char& c : s) c = (char)tolower((unsigned char)c);
    return s;
}

/* check a whole FE10_US.dat */
std::string checkDat(const std::vector<uint8_t>& d) {
    if (d.size() != kDat) return "The file has the wrong size for FE10_US.dat (Fire Emblem: Radiant Dawn, US version).";
    if (memcmp(d.data(), "FE10ASYS", 8) != 0) return "This is not a Fire Emblem: Radiant Dawn save file (FE10_US.dat).";
    if (!blockOk(d.data(), kSys, "FE10ASYS")) return "The save file is damaged (system block checksum wrong).";
    return {};
}

#if defined(__APPLE__) || defined(_WIN32) || defined(__linux__)
/* Wii SD export (data.bin), same layout as tools/formats/wiisave.py / Dolphin WiiSave.cpp.
   The SD key and IV belong to Nintendo and are NOT part of this project: the player supplies them
   (FE10_WII_SD_KEY / FE10_WII_SD_IV, or settings.ini [saves] wii_sd_key / wii_sd_iv, 32 hex
   digits each). Without them only data.bin import is unavailable; FE10_US.dat files work. */
const char* kNoSdKey =
    "Importing a Wii save export (data.bin) needs the Wii SD key and IV. They belong to Nintendo and "
    "are not included. Add them to settings.ini in your Radiant Dawn folder:\n[saves]\nwii_sd_key = "
    "<32 hex digits>\nwii_sd_iv = <32 hex digits>\nSaves as FE10_US.dat (Dolphin's save folder, an "
    "export) import without them.";
bool hexKey(const char* s, uint8_t out[16]) {
    if (!s) return false;
    int n = 0;
    for (const char* p = s; *p && n < 32; p++) {
        int v;
        if (*p >= '0' && *p <= '9') v = *p - '0';
        else if (*p >= 'a' && *p <= 'f') v = *p - 'a' + 10;
        else if (*p >= 'A' && *p <= 'F') v = *p - 'A' + 10;
        else if (*p == ' ' || *p == ':' || *p == '-') continue;
        else return false;
        if (n % 2 == 0) out[n / 2] = (uint8_t)(v << 4);
        else out[n / 2] |= (uint8_t)v;
        n++;
    }
    return n == 32;
}
bool sdKeys(uint8_t key[16], uint8_t iv[16]) {
    const char* k = getenv("FE10_WII_SD_KEY");
    const char* i = getenv("FE10_WII_SD_IV");
    std::string ks = k ? k : fe10_setting("saves.wii_sd_key", "");
    std::string is = i ? i : fe10_setting("saves.wii_sd_iv", "");
    return hexKey(ks.c_str(), key) && hexKey(is.c_str(), iv);
}
bool aesDec(const uint8_t* key, const uint8_t* in, size_t n, const uint8_t* iv, std::vector<uint8_t>& out) {
    out.resize(n);
#if defined(__APPLE__)
    size_t moved = 0;
    return CCCrypt(kCCDecrypt, kCCAlgorithmAES128, 0, key, 16, iv, in, n, out.data(), n, &moved) == kCCSuccess && moved == n;
#elif defined(_WIN32)
    HMODULE bc = LoadLibraryA("bcrypt.dll");
    if (!bc) return false;
    using OpenAlgFn = NTSTATUS(WINAPI*)(BCRYPT_ALG_HANDLE*, LPCWSTR, LPCWSTR, ULONG);
    using CloseAlgFn = NTSTATUS(WINAPI*)(BCRYPT_ALG_HANDLE, ULONG);
    using SetPropFn = NTSTATUS(WINAPI*)(BCRYPT_HANDLE, LPCWSTR, PUCHAR, ULONG, ULONG);
    using GenKeyFn = NTSTATUS(WINAPI*)(BCRYPT_ALG_HANDLE, BCRYPT_KEY_HANDLE*, PUCHAR, ULONG, PUCHAR, ULONG, ULONG);
    using DestroyKeyFn = NTSTATUS(WINAPI*)(BCRYPT_KEY_HANDLE);
    using DecryptFn = NTSTATUS(WINAPI*)(BCRYPT_KEY_HANDLE, PUCHAR, ULONG, VOID*, PUCHAR, ULONG, PUCHAR, ULONG, ULONG*, ULONG);
    auto pOpen = (OpenAlgFn)GetProcAddress(bc, "BCryptOpenAlgorithmProvider");
    auto pClose = (CloseAlgFn)GetProcAddress(bc, "BCryptCloseAlgorithmProvider");
    auto pSetProp = (SetPropFn)GetProcAddress(bc, "BCryptSetProperty");
    auto pGenKey = (GenKeyFn)GetProcAddress(bc, "BCryptGenerateSymmetricKey");
    auto pDestroy = (DestroyKeyFn)GetProcAddress(bc, "BCryptDestroyKey");
    auto pDec = (DecryptFn)GetProcAddress(bc, "BCryptDecrypt");
    if (!pOpen || !pClose || !pSetProp || !pGenKey || !pDestroy || !pDec) return false;
    BCRYPT_ALG_HANDLE alg = nullptr;
    BCRYPT_KEY_HANDLE hKey = nullptr;
    if (pOpen(&alg, BCRYPT_AES_ALGORITHM, nullptr, 0) < 0) return false;
    const wchar_t mode[] = BCRYPT_CHAIN_MODE_CBC;
    if (pSetProp(alg, BCRYPT_CHAINING_MODE, (PUCHAR)mode, sizeof mode, 0) < 0) { pClose(alg, 0); return false; }
    if (pGenKey(alg, &hKey, nullptr, 0, (PUCHAR)key, 16, 0) < 0) { pClose(alg, 0); return false; }
    uint8_t ivCopy[16];
    memcpy(ivCopy, iv, 16);
    ULONG moved = 0;
    NTSTATUS st = pDec(hKey, (PUCHAR)in, (ULONG)n, nullptr, ivCopy, 16, out.data(), (ULONG)n, &moved, 0);
    pDestroy(hKey);
    pClose(alg, 0);
    return st >= 0 && moved == n;
#elif defined(__linux__)
    /* OpenSSL's libcrypto, loaded at run time (no build dependency; present on every desktop) */
    static void* lib = [] {
        for (const char* n : {"libcrypto.so.3", "libcrypto.so.1.1", "libcrypto.so"})
            if (void* h = dlopen(n, RTLD_NOW | RTLD_LOCAL)) return h;
        return (void*)nullptr;
    }();
    if (!lib) return false;
    using NewFn = void* (*)();
    using FreeFn = void (*)(void*);
    using CipherFn = const void* (*)();
    using InitFn = int (*)(void*, const void*, void*, const unsigned char*, const unsigned char*);
    using PadFn = int (*)(void*, int);
    using UpdFn = int (*)(void*, unsigned char*, int*, const unsigned char*, int);
    using FinFn = int (*)(void*, unsigned char*, int*);
    auto cNew = (NewFn)dlsym(lib, "EVP_CIPHER_CTX_new");
    auto cFree = (FreeFn)dlsym(lib, "EVP_CIPHER_CTX_free");
    auto cAes = (CipherFn)dlsym(lib, "EVP_aes_128_cbc");
    auto cInit = (InitFn)dlsym(lib, "EVP_DecryptInit_ex");
    auto cPad = (PadFn)dlsym(lib, "EVP_CIPHER_CTX_set_padding");
    auto cUpd = (UpdFn)dlsym(lib, "EVP_DecryptUpdate");
    auto cFin = (FinFn)dlsym(lib, "EVP_DecryptFinal_ex");
    if (!cNew || !cFree || !cAes || !cInit || !cPad || !cUpd || !cFin) return false;
    void* c = cNew();
    if (!c) return false;
    int l1 = 0, l2 = 0;
    bool ok = cInit(c, cAes(), nullptr, key, iv) == 1 && cPad(c, 0) == 1 &&
              cUpd(c, out.data(), &l1, in, (int)n) == 1 && cFin(c, out.data() + l1, &l2) == 1 && (size_t)(l1 + l2) == n;
    cFree(c);
    return ok;
#endif
}
std::string readDataBin(const std::vector<uint8_t>& d, Source& s) {
    if (d.size() < 0xF140) return "The file is too short for a Wii save export (data.bin).";
    uint8_t key[16], sdIv[16];
    if (!sdKeys(key, sdIv)) return kNoSdKey;
    std::vector<uint8_t> hdr;
    if (!aesDec(key, d.data(), 0xF0C0, sdIv, hdr)) return "data.bin could not be decrypted.";
    if (be64(hdr.data()) != 0x0001000052464545ull) {
        if (memcmp(hdr.data(), "\0\1\0\0", 4) == 0) {
            char id[5] = {(char)hdr[4], (char)hdr[5], (char)hdr[6], (char)hdr[7], 0};
            return std::string("This Wii save export belongs to another game or region (") + id +
                   "). Only the US version of Radiant Dawn (RFEE) is supported.";
        }
        return "This is not a Wii save export (data.bin), or the Wii SD key/IV in settings.ini are wrong.";
    }
    const uint8_t* bk = d.data() + 0xF0C0;
    if (memcmp(bk + 4, "Bk\0\1", 4) != 0) return "This is not a Wii save export (Bk header missing).";
    uint32_t bsize = be32(hdr.data() + 8);
    if (bsize >= kBanner && 0x20 + bsize <= hdr.size()) s.banner.assign(hdr.begin() + 0x20, hdr.begin() + 0x20 + kBanner);
    uint32_t files = be32(bk + 12);
    size_t pos = 0xF140;
    for (uint32_t i = 0; i < files && pos + 0x80 <= d.size(); i++) {
        const uint8_t* fh = d.data() + pos;
        if (be32(fh) != 0x03ADF17E) return "data.bin is damaged (file header).";
        uint32_t size = be32(fh + 4);
        uint8_t type = fh[10];
        std::string name((const char*)fh + 11, strnlen((const char*)fh + 11, 0x45));
        pos += 0x80;
        if (type != 1) continue;
        size_t padded = (size + 0x3F) & ~(size_t)0x3F;
        if (pos + padded > d.size()) return "data.bin is cut off.";
        if (name == kDatName) {
            std::vector<uint8_t> plain;
            if (!aesDec(key, d.data() + pos, padded, fh + 0x50, plain)) return "data.bin could not be decrypted.";
            s.dat.assign(plain.begin(), plain.begin() + size);
        }
        pos += padded;
    }
    if (s.dat.empty()) return "data.bin has no FE10_US.dat inside.";
    return checkDat(s.dat);
}
#endif

/* everything the player may pick: a folder or file of FE10_US.dat, banner.bin, a .rdsave, data.bin */
Source readSource(std::string path) {
    Source s;
    while (path.size() > 1 && (path.back() == '/' || path.back() == '\\')) path.pop_back();
    if (isDir(path)) {
        if (isFile(path + "/" + kDatName)) path += std::string("/") + kDatName;
        else {
            s.err = "This folder has no FE10_US.dat. Choose an exported saves folder, Dolphin's save folder of the game "
                    "(Wii/title/00010000/52464545/data), a .rdsave file or a Wii data.bin.";
            return s;
        }
    }
    std::string name = lower(baseOf(path));
    if (name == "banner.bin" && isFile(dirOf(path) + "/" + kDatName)) path = dirOf(path) + "/" + kDatName, name = lower(kDatName);
    std::vector<uint8_t> d;
    if (!readFile(path, d)) {
        s.err = "The file could not be read: " + path;
        return s;
    }
    if (d.size() == kRd && memcmp(d.data(), "RDSAVE01", 8) == 0) {
        s.what = "slot file";
        s.rdSlot = d[0x0F];
        s.rdSave.assign(d.begin() + 0x40, d.begin() + 0x40 + kSlot);
        s.rdSusp.assign(d.begin() + 0x40 + kSlot, d.end());
        if (!s.has(0)) s.err = "The slot file is damaged (checksum wrong) or holds no save.";
        return s;
    }
    if (name.size() == 11 && name.compare(0, 5, "fe10_") == 0 && name.compare(7, 4, ".dat") == 0 && name != lower(kDatName)) {
        s.err = "This save is from another region (" + baseOf(path) + "). Only the US version of Radiant Dawn (FE10_US.dat) is supported.";
        return s;
    }
    if (d.size() == kDat) {
        s.what = "save file";
        s.err = checkDat(d);
        s.dat = std::move(d);
        std::vector<uint8_t> b;
        if (readFile(dirOf(path) + "/" + kBannerName, b) && b.size() == kBanner && memcmp(b.data(), "WIBN", 4) == 0) s.banner = b;
        return s;
    }
#if defined(__APPLE__) || defined(_WIN32) || defined(__linux__)
    if (d.size() >= 0xF140) {
        s.what = "Wii save export";
        s.err = readDataBin(d, s);
        return s;
    }
#endif
    if (name.size() > 4 && name.compare(name.size() - 4, 4, ".dat") == 0 && name != lower(kDatName))
        s.err = "Only the US version of Radiant Dawn (FE10_US.dat) is supported.";
    else
        s.err = "This is not a Radiant Dawn save: choose FE10_US.dat, an exported saves folder, a .rdsave file or a Wii data.bin.";
    return s;
}

/* local saves */
std::string localDir() { return fe10_nand_data_dir(); }
bool readLocal(std::vector<uint8_t>& dat) { return readFile(localDir() + "/" + kDatName, dat) && checkDat(dat).empty(); }

/* the menu asks every frame: read the file again only when it changed */
std::vector<std::string> localSlotTexts() {
    static std::mutex mu;
#if defined(__APPLE__)
    static struct timespec lastM;
#else
    static time_t lastM = 0;
#endif
    static off_t lastSize = -1;
    static std::vector<std::string> cache;
    std::lock_guard lk{mu};
    struct stat st;
    bool have = stat((localDir() + "/" + kDatName).c_str(), &st) == 0;
#if defined(__APPLE__)
    if (!have) st.st_size = -2, st.st_mtimespec = {};
    bool changed = cache.empty() || st.st_size != lastSize || st.st_mtimespec.tv_sec != lastM.tv_sec ||
                   st.st_mtimespec.tv_nsec != lastM.tv_nsec;
#else
    if (!have) st.st_size = -2, st.st_mtime = 0;
    bool changed = cache.empty() || st.st_size != lastSize || st.st_mtime != lastM;
#endif
    if (changed) {
        std::vector<uint8_t> d;
        bool ok = have && readLocal(d);
        cache.clear();
        for (int i = 0; i < 6; i++)
            cache.push_back(ok ? slotText(d.data() + kSys + i * kSlot, d.data() + kSys + (6 + i) * kSlot) : "empty");
        lastSize = st.st_size;
#if defined(__APPLE__)
        lastM = st.st_mtimespec;
#else
        lastM = st.st_mtime;
#endif
    }
    return cache;
}

/* ------------------------------------------------------------------ actions (game thread) */

std::string exportAll(std::string dst) {
    std::vector<uint8_t> d, b;
    if (!readLocal(d)) return "!There are no saves to export yet.";
    readFile(localDir() + "/" + kBannerName, b);
    while (dst.size() > 1 && (dst.back() == '/' || dst.back() == '\\')) dst.pop_back();
    if (isFile(dst)) return "!" + dst + " is a file, not a folder.";
    makeDir(dst);
    if (!isDir(dst)) return "!The folder could not be created: " + dst;
    if (!writeFile(dst + "/" + kDatName, d.data(), d.size())) return "!Writing " + dst + "/" + kDatName + " failed.";
    if (b.size() == kBanner && !writeFile(dst + "/" + kBannerName, b.data(), b.size())) return "!Writing banner.bin failed.";
    fprintf(stderr, "fe10-saves: exported all saves to %s\n", dst.c_str());
    return "Exported all saves to " + dst;
}

std::string exportSlot(int i, std::string dst) {
    std::vector<uint8_t> d;
    if (!readLocal(d)) return "!There are no saves to export yet.";
    const uint8_t* sv = d.data() + kSys + i * kSlot;
    const uint8_t* sp = d.data() + kSys + (6 + i) * kSlot;
    if (!slotOk(sv) && !slotOk(sp)) return "!Slot " + std::to_string(i + 1) + " is empty.";
    if (lower(dst).size() < 7 || lower(dst).compare(dst.size() - 7, 7, ".rdsave") != 0) dst += ".rdsave";
    std::vector<uint8_t> o(kRd, 0);
    memcpy(o.data(), "RDSAVE01", 8);
    o[0x0B] = (slotOk(sv) ? 1 : 0) | (slotOk(sp) ? 2 : 0);
    o[0x0F] = (uint8_t)i;
    snprintf((char*)o.data() + 0x10, 0x30, "%s", slotText(sv, sp).c_str());
    if (slotOk(sv)) memcpy(o.data() + 0x40, sv, kSlot);
    else memset(o.data() + 0x40, 0xFF, kSlot);
    if (slotOk(sp)) memcpy(o.data() + 0x40 + kSlot, sp, kSlot);
    else memset(o.data() + 0x40 + kSlot, 0xFF, kSlot);
    if (!writeFile(dst, o.data(), o.size())) return "!Writing " + dst + " failed.";
    fprintf(stderr, "fe10-saves: exported slot %d to %s\n", i + 1, dst.c_str());
    return "Exported slot " + std::to_string(i + 1) + " to " + dst;
}

std::string gBackupDir;   /* last import backup */

/* from: source slot 0..5 or -1 = everything; to: target slot 0..5 */
std::string importSaves(const std::string& path, int from, int to) {
    Source s = readSource(path);
    if (!s.err.empty()) return "!" + s.err;
    if (!s.full()) from = 0;
    if (from >= 0 && !s.has(from)) return "!The chosen slot of the import is empty.";
    if (from >= 0 && (to < 0 || to > 5)) return "!No target slot.";
    if (fe10_nand_busy()) return "!The game is saving right now. Try again.";
    std::string dir = localDir();
    std::vector<uint8_t> local, localBanner;
    bool haveLocal = readLocal(local);
    readFile(dir + "/" + kBannerName, localBanner);
    if (localBanner.size() != kBanner) localBanner.clear();

    std::vector<uint8_t> dat;
    std::vector<uint8_t> banner;   /* written too when not empty */
    if (from < 0) {
        for (int i = 0; i < 12; i++) {
            const uint8_t* bl = s.dat.data() + kSys + i * kSlot;
            if (!slotEmpty(bl) && !slotOk(bl))
                return "!" + std::string(i < 6 ? "Save" : "Battle save") + " slot " + std::to_string(i % 6 + 1) +
                       " of the import is damaged (checksum wrong). Import the other slots one by one instead.";
        }
        dat = s.dat;
        uint32_t want = be32(dat.data() + 0x3B0);
        if (!s.banner.empty() && crc32(s.banner.data(), kBanner) == want) banner = s.banner;
        else if (!localBanner.empty()) {
            put32(dat.data() + 0x3B0, crc32(localBanner.data(), kBanner));   /* the game checks it at boot */
            blockFix(dat.data(), kSys);
        } else if (!s.banner.empty()) {
            banner = s.banner;
            put32(dat.data() + 0x3B0, crc32(banner.data(), kBanner));
            blockFix(dat.data(), kSys);
        } else
            return "!The import has no banner.bin and there is none here yet: start a new game once, then import again.";
    } else {
        if (!haveLocal) {
            if (!s.full()) return "!There is no save file here yet: start a new game once (or import all saves), then import the slot.";
            return "!There is no save file here yet: choose \"all saves\" for the first import.";
        }
        if (localBanner.empty()) return "!banner.bin is missing in the save folder.";
        dat = local;
        uint8_t* sv = dat.data() + kSys + to * kSlot;
        uint8_t* sp = dat.data() + kSys + (6 + to) * kSlot;
        const uint8_t* fs = s.save(from);
        const uint8_t* fp = s.susp(from);
        if (slotOk(fs)) {
            memcpy(sv, fs, kSlot);
            sv[0x30] = (uint8_t)to;
            blockFix(sv, kSlot);
        } else
            memset(sv, 0xFF, kSlot);
        if (slotOk(fp)) {   /* the battle save of this slot comes along; an old one would belong to another game */
            memcpy(sp, fp, kSlot);
            sp[0x30] = (uint8_t)to;
            sp[0x32] = (uint8_t)to;
            blockFix(sp, kSlot);
        } else
            memset(sp, 0xFF, kSlot);
    }
    if (checkDat(dat) != "") return "!Internal check failed, nothing was changed.";

    /* never lose a save: copy everything that is there first */
    char bk[1024] = "";
    if (haveLocal || !localBanner.empty() || isFile(dir + "/" + kDatName)) {
        if (!fe10_nand_backup("import", bk, sizeof bk) || !bk[0]) return "!The current saves could not be backed up, so nothing was imported.";
        gBackupDir = bk;
    }
    makeDir(dir);
    if (!banner.empty() && !writeFile(dir + "/" + kBannerName, banner.data(), banner.size()))
        return "!Writing banner.bin failed; nothing else was changed. Backup: " + std::string(bk);
    if (!writeFile(dir + "/" + kDatName, dat.data(), dat.size()))
        return "!Writing the save file failed. Your saves are in " + std::string(bk);
    fprintf(stderr, "fe10-saves: imported %s from %s into %s (backup %s)\n",
            from < 0 ? "all saves" : ("slot " + std::to_string(from + 1) + " -> slot " + std::to_string(to + 1)).c_str(),
            path.c_str(), dir.c_str(), bk);
    return "";
}

/* restart the program so that the game reads the imported saves from the beginning */
[[noreturn]] void restart() {
    fprintf(stderr, "fe10-saves: restart\n");
    fflush(nullptr);
    if (getenv("FE10_SAVES_NO_RESTART")) _exit(0);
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
        for (int fd = 3; fd < 256; fd++) fcntl(fd, F_SETFD, FD_CLOEXEC);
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
    HMODULE cd = LoadLibraryA("comdlg32.dll");
    if (!cd) return "";
    using DlgFn = BOOL(WINAPI*)(LPOPENFILENAMEA);
    auto pDlg = (DlgFn)GetProcAddress(cd, save ? "GetSaveFileNameA" : "GetOpenFileNameA");
    if (!pDlg) return "";
    char file[MAX_PATH] = "";
    if (!defName.empty()) snprintf(file, sizeof file, "%s", defName.c_str());
    OPENFILENAMEA ofn{};
    ofn.lStructSize = sizeof(ofn);
    ofn.lpstrFilter = "Radiant Dawn Saves (*.dat;*.rdsave;*.bin)\0*.dat;*.rdsave;*.bin\0All Files (*.*)\0*.*\0";
    ofn.lpstrFile = file;
    ofn.nMaxFile = sizeof(file);
    ofn.lpstrTitle = prompt.c_str();
    ofn.Flags = (save ? OFN_OVERWRITEPROMPT : (OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST)) | OFN_NOCHANGEDIR;
    return pDlg(&ofn) ? std::string(file) : std::string();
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
    std::string text = msg;
    if (popup && !popup->empty()) {
        int sel = std::clamp(def, 0, (int)popup->size() - 1);
        if (pick) *pick = sel;
        text += "\n\nSelected: " + (*popup)[sel];
    }
    UINT flags = (caution ? MB_ICONWARNING : MB_ICONINFORMATION);
    if (!b1) flags |= MB_OK;
    else if (b2) flags |= MB_YESNOCANCEL;
    else flags |= MB_OKCANCEL;
    int r = MessageBoxA(nullptr, text.c_str(), title.c_str(), flags);
    if (r == IDOK || r == IDYES) return 0;
    if (r == IDNO) return 2;
    if (r == IDCANCEL) return 1;
    return -1;
}
#elif defined(__linux__)
/* SDL message box: buttons as given; a popup list is shown as text with its default chosen (as on Windows) */
int alert(const std::string& title, const std::string& msg, const char* b0, const char* b1, const char* b2 = nullptr,
          const std::vector<std::string>* popup = nullptr, int* pick = nullptr, int def = 0, bool caution = false) {
    std::string text = msg;
    if (popup && !popup->empty()) {
        int sel = std::clamp(def, 0, (int)popup->size() - 1);
        if (pick) *pick = sel;
        text += "\n\nSelected: " + (*popup)[sel];
    }
    SDL_MessageBoxButtonData bt[3];
    int n = 0;
    bt[n++] = {SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, 0, b0};
    if (b2) bt[n++] = {0, 2, b2};
    if (b1) bt[n++] = {SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, 1, b1};
    SDL_MessageBoxData d = {};
    d.flags = caution ? SDL_MESSAGEBOX_WARNING : SDL_MESSAGEBOX_INFORMATION;
    d.title = title.c_str();
    d.message = text.c_str();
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

std::string slotLine(int i, const std::string& t) { return "Slot " + std::to_string(i + 1) + ": " + t; }

/* Dolphin's own copy of the game's save folder */
std::string dolphinDat() {
#if defined(_WIN32)
    if (const char* a = getenv("APPDATA"); a && *a) {
        std::string p = std::string(a) + "\\Dolphin Emulator\\Wii\\title\\00010000\\52464545\\data\\" + kDatName;
        if (isFile(p)) return p;
    }
    const char* u = getenv("USERPROFILE");
    return std::string(u ? u : "") + "\\Documents\\Dolphin Emulator\\Wii\\title\\00010000\\52464545\\data\\" + kDatName;
#elif defined(__linux__)
    const char* h = getenv("HOME");
    const char* x = getenv("XDG_DATA_HOME");
    std::string base = x && *x == '/' ? std::string(x) : std::string(h ? h : "") + "/.local/share";
    std::string tail = "/Wii/title/00010000/52464545/data/" + std::string(kDatName);
    for (const std::string& c : {base + "/dolphin-emu" + tail, std::string(h ? h : "") + "/.var/app/org.DolphinEmu.dolphin-emu/data/dolphin-emu" + tail,
                                 std::string(h ? h : "") + "/.dolphin-emu" + tail})
        if (isFile(c)) return c;
    return base + "/dolphin-emu" + tail;
#else
    const char* h = getenv("HOME");
    return std::string(h ? h : "") + "/Library/Application Support/Dolphin/Wii/title/00010000/52464545/data/" + kDatName;
#endif
}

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
        std::vector<std::string> mine = localSlotTexts();
        const std::string safe = "\n\nYour current saves are copied to the save_backups folder first. The game restarts "
                                 "after the import (progress since your last save is lost).";
        if (s.full()) {
            /* step 1: everything or one slot */
            std::vector<std::string> items = {"All saves (replaces every slot here)"};
            std::vector<int> map = {-1};
            for (int i = 0; i < 6; i++)
                if (s.has(i)) {
                    items.push_back(slotLine(i, slotText(s.save(i), s.susp(i))));
                    map.push_back(i);
                }
            int pick = 0;
            std::string here;
            for (int i = 0; i < 6; i++) here += "\n" + slotLine(i, mine[i]);
            int b = alert("Import saves", "What do you want to import from this " + s.what + "?\n\nYour saves now:" + here,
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
        std::vector<std::string> items;
        int def = s.full() ? from : std::clamp(s.rdSlot, 0, 5);
        for (int i = 0; i < 6; i++) items.push_back(slotLine(i, mine[i]));
        int pick = def;
        int b = alert("Import into which slot?",
                      "Import: " + slotText(s.save(from), s.susp(from)) +
                          "\n\nThe slot you choose is replaced (with its battle save)." + safe,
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
        else if (field(0) == "ask_import_dolphin") askImport(dolphinDat());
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
    makeDir(p);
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
    GRow a = grow_action("Export All Saves...", askExportAll,
                         "Writes FE10_US.dat and banner.bin into a new folder: a copy of everything, usable in Dolphin too.");
    a.enabled = !gBusy;
    r.push_back(a);
    r.push_back(grow_info("Export one slot (with its battle save):"));
    std::vector<std::string> t = localSlotTexts();
    for (int i = 0; i < 6; i++) {
        GRow s = grow_action(slotLine(i, t[i]), [i] { askExportSlot(i); },
                             "Writes this slot and its battle save into one .rdsave file.");
        s.enabled = !gBusy && t[i] != "empty" && t[i] != "damaged";
        r.push_back(s);
    }
    GRow im = grow_action("Import Saves...", [] { askImport(); },
                          "From an exported folder, a .rdsave file, Dolphin's FE10_US.dat or a Wii data.bin: all saves or one slot. "
                          "Your saves are backed up first; the game restarts.");
    im.enabled = !gBusy;
    r.push_back(im);
    static bool sDolphin = isFile(dolphinDat());   /* once: the page is built every frame */
    if (sDolphin) {
        GRow d = grow_action("Import from Dolphin...", [] { askImport(dolphinDat()); },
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
    GRow pi = grow_action("Import Path of Radiance Save...", [] { askPorImport(); },
                          "A Path of Radiance save (.gci from Dolphin or the Path of Radiance port, or a memory card "
                          "image .raw). It acts as the GameCube memory card in slot A: at a New Game the game offers to "
                          "load its clear data (stronger allies, Path of Radiance supports in the library).");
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
    r.push_back(grow_action("Show Backups in " FE10_FILE_MANAGER, [] { openInFinder(backupsDir()); },
                            "Copies of your saves: made at every start, before saving (every 10 minutes) and before every import."));
    r.push_back(grow_action("Show Save Folder in " FE10_FILE_MANAGER, [] { openInFinder(localDir()); },
                            "The folder the game saves to (FE10_US.dat, banner.bin)."));
    GRow n = grow_info("Dolphin: right-click the game, Open Wii Save Folder, and copy FE10_US.dat (and banner.bin) "
                       "from or into it while Dolphin is closed.");
    n.wrap = true;
    r.push_back(n);
}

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
    static bool sDolphin = isFile(dolphinDat());
    if (sDolphin) {
        ImGui::SameLine();
        if (ImGui::Button("Import from Dolphin...")) askImport(dolphinDat());
    }
    std::vector<std::string> t = localSlotTexts();
    for (int i = 0; i < 6; i++) {
        ImGui::PushID(i);
        ImGui::BeginDisabled(t[i] == "empty" || t[i] == "damaged");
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
    ImGui::TextDisabled("Used as the memory card in slot A: start a New Game and the game asks whether to load the clear data.");
    ImGui::Separator();
    if (ImGui::Button("Show backups in " FE10_FILE_MANAGER)) openInFinder(backupsDir());
    ImGui::SameLine();
    if (ImGui::Button("Show save folder")) openInFinder(localDir());
    ImGui::TextDisabled("Before every import all saves are copied to save_backups; the game restarts after an import.");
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
