/* Save formats and file operations shared by the launcher and in-game menu. */
#include "fe10/save_transfer.hpp"
#include "fe10/mods.h"
#include "fe10/replacefile.h"

#include <array>
#include <algorithm>
#include <atomic>
#include <ctime>
#include <cctype>
#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <utility>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <bcrypt.h>
#include <io.h>
#else
#include <unistd.h>
#endif

#if defined(__APPLE__)
#include <CommonCrypto/CommonCryptor.h>
#elif defined(__linux__)
#include <dlfcn.h>
#endif

extern "C" const char* fe10_nand_data_dir(void);
extern "C" const char* fe10_nand_local_data_dir(void);
extern "C" const char* fe10_nand_backup_dir(void);
extern "C" int fe10_nand_busy(void);
extern "C" int fe10_nand_backup(const char* why, char* out, int size);
extern "C" int fe10_nand_backup_before_restore(char* out, int size);

namespace fe10::saves {
namespace fs = std::filesystem;
namespace {
constexpr size_t kSys = 0x4000, kSlot = 0x18000, kDat = 0x124000, kBanner = 0xF0A0;
constexpr size_t kRd = 0x40 + 2 * kSlot;   /* .rdsave */
const char* kDatName = "FE10_US.dat";
const char* kBannerName = "banner.bin";

/* ------------------------------------------------------------------ format */

uint32_t crc32(const uint8_t* p, size_t n, uint32_t skipAt = UINT32_MAX) {
    static const auto t = [] {
        std::array<uint32_t, 256> table{};
        for (uint32_t i = 0; i < table.size(); i++) {
            uint32_t c = i;
            for (int k = 0; k < 8; k++) c = c & 1 ? 0xEDB88320u ^ (c >> 1) : c >> 1;
            table[i] = c;
        }
        return table;
    }();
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
/* "Part I, Chapter 4", from the short name */
std::string chapterTitle(int c) {
    const std::string name = chapterName(c);
    if (name == "Prologue") return "Part I, Prologue";
    if (name.size() < 3 || name[1] != '-') return name;
    static const char* const parts[] = {"I", "II", "III", "IV"};
    const std::string rest = name.substr(2);
    return std::string("Part ") + parts[name[0] - '1'] + ", " +
           (rest == "P" ? "Prologue" : rest == "E" ? "Endgame" : rest[0] == 'E' ? "Endgame " + rest.substr(2) : "Chapter " + rest);
}
const char* diffName(int d) { return d == 0 ? "Easy" : d == 1 ? "Normal" : d == 2 ? "Hard" : "?"; }

/* "1-4, Normal, 3:12 h" (+ ", Battle Save 1-5 turn 3") */
std::string describeSlot(const uint8_t* save, const uint8_t* susp) {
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

/* wait: on Windows, tries for up to a second while another program holds the file (replacefile.h) */
FILE* openFile(const fs::path& path, const char* mode, bool wait = true) {
    for (int k = 0;; k++) {
#ifdef _WIN32
        FILE* f = _wfopen(path.c_str(), mode[0] == 'r' ? L"rb" : L"wbx");
#else
        FILE* f = fopen(path.c_str(), mode);
#endif
        if (f || !wait || errno != EACCES || k == fe10::kFileTries) return f;
        fe10::fileWait();
    }
}

bool readFile(const fs::path& path, std::vector<uint8_t>& out, bool wait = true) {
    constexpr size_t max = 64u << 20;
    out.clear();
    FILE* f = openFile(path, "rb", wait);
    if (!f) return false;
    uint8_t buf[1 << 16];
    size_t n;
    while ((n = fread(buf, 1, sizeof buf, f)) > 0 && out.size() <= max)
        out.insert(out.end(), buf, buf + n);
    const bool ok = !ferror(f) && out.size() <= max;
    fclose(f);
    if (!ok) out.clear();
    return ok;
}

/* Write and flush a temporary file before publishing it under the destination name. */
bool writeFile(const fs::path& path, const uint8_t* data, size_t size, bool replace = true) {
    static std::atomic<unsigned> next{0};
#ifdef _WIN32
    const auto pid = GetCurrentProcessId();
#else
    const auto pid = getpid();
#endif
    fs::path tmp = path;
    tmp += ".fe10tmp." + std::to_string(pid) + "." + std::to_string(next++);
    FILE* f = openFile(tmp, "wbx");
    if (!f) return false;
    bool ok = fwrite(data, 1, size, f) == size;
#ifdef _WIN32
    ok &= fflush(f) == 0 && _commit(_fileno(f)) == 0;
    ok &= fclose(f) == 0;
    if (ok) ok = replace ? !fe10::replaceFile(tmp, path) : MoveFileExW(tmp.c_str(), path.c_str(), 0) != 0;
    if (!ok) fe10::removeFile(tmp);
#else
    ok &= fflush(f) == 0 && fsync(fileno(f)) == 0;
    ok &= fclose(f) == 0;
    if (ok) ok = (replace ? rename(tmp.c_str(), path.c_str()) : link(tmp.c_str(), path.c_str())) == 0;
    if (!ok || !replace) unlink(tmp.c_str());
#endif
    return ok;
}

bool isDir(const fs::path& path) {
    std::error_code ec;
    return fs::is_directory(path, ec);
}

bool isFile(const fs::path& path) {
    std::error_code ec;
    return fs::is_regular_file(path, ec);
}

fs::path localDir() { return fe10_nand_data_dir(); }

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

/* why the saves here cannot be used */
std::string localProblem(const Source& local) {
    return local.unreadable ? "Your save file here could not be read. It may be in use by another program, for example a virus scanner, "
                              "a backup or a sync program. Your saves have not been changed. Try again."
                            : "Your save file here is damaged (FE10_US.dat).";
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
    static HMODULE bc = LoadLibraryA("bcrypt.dll");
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
    if (bsize >= kBanner && bsize <= hdr.size() - 0x20) s.banner.assign(hdr.begin() + 0x20, hdr.begin() + 0x20 + kBanner);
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
        size_t padded = (static_cast<size_t>(size) + 0x3F) & ~(size_t)0x3F;
        if (pos + padded > d.size()) return "data.bin is cut off.";
        if (name == kDatName) {
            if (size != kDat) return "The file has the wrong size for FE10_US.dat.";
            std::vector<uint8_t> plain;
            if (!aesDec(key, d.data() + pos, padded, fh + 0x50, plain)) return "data.bin could not be decrypted.";
            s.dat.assign(plain.begin(), plain.begin() + size);
        }
        pos += padded;
    }
    if (s.dat.empty()) return "data.bin has no FE10_US.dat inside.";
    if (!s.banner.empty() && memcmp(s.banner.data(), "WIBN", 4) != 0) s.banner.clear();
    return checkDat(s.dat);
}
#endif

} // namespace

std::string displayPath(const fs::path& path) {
    const auto text = path.u8string();
    return std::string(text.begin(), text.end());
}

const uint8_t* Source::save(int slot) const {
    if (slot < 0 || slot >= 6) return nullptr;
    if (full()) return dat.size() == kDat ? dat.data() + kSys + slot * kSlot : nullptr;
    return slot == 0 && rdSave.size() == kSlot ? rdSave.data() : nullptr;
}

const uint8_t* Source::susp(int slot) const {
    if (slot < 0 || slot >= 6) return nullptr;
    if (full()) return dat.size() == kDat ? dat.data() + kSys + (6 + slot) * kSlot : nullptr;
    return slot == 0 && rdSusp.size() == kSlot ? rdSusp.data() : nullptr;
}

bool Source::has(int slot) const {
    const auto* normal = save(slot);
    const auto* battle = susp(slot);
    return (normal && slotOk(normal)) || (battle && slotOk(battle));
}

std::string Source::slotText(int slot) const { return describeSlot(save(slot), susp(slot)); }

SlotInfo Source::slotInfo(int slot) const {
    const auto* normal = save(slot);
    const auto* battle = susp(slot);
    SlotInfo info;
    info.save = normal && slotOk(normal);
    info.battle = battle && slotOk(battle);
    info.damaged = !info.save && !info.battle &&
                   ((normal && !slotEmpty(normal)) || (battle && !slotEmpty(battle)));
    if (info.battle) {
        info.turn = unsigned(battle[0x38] << 8 | battle[0x39]);
        info.saved = be64(battle + 0x20);
    }
    if (info.save) info.saved = std::max(info.saved, be64(normal + 0x20));
    if (const auto* shown = info.save ? normal : info.battle ? battle : nullptr) {
        const uint64_t minutes = be64(shown + 0x28) / 60750000ull / 60;
        char time[32];
        snprintf(time, sizeof time, "%llu:%02llu", (unsigned long long)(minutes / 60), (unsigned long long)(minutes % 60));
        info.time = time;
        info.title = chapterTitle(shown[0x36]);
        info.difficulty = diffName(shown[0x35]);
    }
    return info;
}

/* everything the player may pick: a folder or file of FE10_US.dat, banner.bin, a .rdsave, data.bin */
Source readSource(fs::path path, bool wait) {
    Source s;
    if (isDir(path)) {
        if (isFile(path / kDatName)) path /= kDatName;
        else {
            s.err = "This folder has no FE10_US.dat. Choose an exported saves folder, Dolphin's save folder of the game "
                    "(Wii/title/00010000/52464545/data), a .rdsave file or a Wii data.bin.";
            return s;
        }
    }
    std::string name = lower(displayPath(path.filename()));
    if (name == "banner.bin" && isFile(path.parent_path() / kDatName)) {
        path = path.parent_path() / kDatName;
        name = lower(kDatName);
    }
    s.path = path;
    std::vector<uint8_t> d;
    if (!readFile(path, d, wait)) {
        s.unreadable = true;
        s.err = "The file could not be read: " + displayPath(path);
        return s;
    }
    if (name != lower(kDatName) && d.size() == kRd && memcmp(d.data(), "RDSAVE01", 8) == 0) {
        s.what = "slot file";
        s.rdSlot = d[0x0F];
        s.rdSave.assign(d.begin() + 0x40, d.begin() + 0x40 + kSlot);
        s.rdSusp.assign(d.begin() + 0x40 + kSlot, d.end());
        if (!s.has(0)) s.err = "The slot file is damaged (checksum wrong) or holds no save.";
        return s;
    }
    if (name.size() == 11 && name.compare(0, 5, "fe10_") == 0 && name.compare(7, 4, ".dat") == 0 && name != lower(kDatName)) {
        s.err = "This save is from another region (" + displayPath(path.filename()) + "). Only the US version of Radiant Dawn (FE10_US.dat) is supported.";
        return s;
    }
    if (d.size() == kDat || name == lower(kDatName)) {
        s.what = "save file";
        s.err = checkDat(d);
        s.dat = std::move(d);
        std::vector<uint8_t> b;
        if (readFile(path.parent_path() / kBannerName, b) && b.size() == kBanner && memcmp(b.data(), "WIBN", 4) == 0) s.banner = b;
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

Source localSaves(bool wait) {
    const auto path = localDir() / kDatName;
    std::error_code ec;
    if (!fs::exists(path, ec) && !ec) return {};
    if (fs::file_size(path, ec) == 0 && !ec) return {};   /* left behind when creating it was interrupted (nand_host.cpp) */
    Source s = readSource(path, wait);
    if (s.unreadable) s.err = localProblem(s);
    return s;
}

std::string exportAll(const fs::path& dst) {
    std::vector<uint8_t> b;
    const Source local = localSaves();
    if (!local.err.empty()) return "!" + localProblem(local);
    if (!local.full()) return "!There are no saves to export yet.";
    const auto& d = local.dat;
    readFile(localDir() / kBannerName, b);
    std::error_code ec;
    fs::create_directories(dst, ec);
    if (!isDir(dst)) return "!The folder could not be created: " + displayPath(dst);
    if (!writeFile(dst / kDatName, d.data(), d.size())) return "!Writing " + displayPath(dst / kDatName) + " failed.";
    if (b.size() == kBanner && !writeFile(dst / kBannerName, b.data(), b.size())) return "!Writing banner.bin failed.";
    fprintf(stderr, "fe10-saves: exported all saves to %s\n", displayPath(dst).c_str());
    return "Exported all saves to " + displayPath(dst);
}

std::string exportAllToNewFolder(const fs::path& parent) {
    const auto now = std::time(nullptr);
    char stamp[32] = "";
    std::strftime(stamp, sizeof stamp, "%Y-%m-%d %H%M%S", std::localtime(&now));
    const std::string base = std::string("Radiant Dawn Saves ") + stamp;
    for (int suffix = 1; suffix <= 100; ++suffix) {
        const auto dst = parent / (suffix == 1 ? base : base + " (" + std::to_string(suffix) + ")");
        std::error_code ec;
        if (fs::create_directory(dst, ec)) {
            const auto result = exportAll(dst);
            if (result.starts_with('!')) {
                fs::remove(dst / kDatName, ec);
                fs::remove(dst / kBannerName, ec);
                fs::remove(dst, ec);
            }
            return result;
        }
        if (ec) break;
    }
    return "!A new export folder could not be created in " + displayPath(parent);
}

std::string exportSlot(int i, fs::path dst, bool replace) {
    if (i < 0 || i >= 6) return "!No source slot was selected.";
    const Source local = localSaves();
    if (!local.err.empty()) return "!" + localProblem(local);
    if (!local.full()) return "!There are no saves to export yet.";
    const auto& d = local.dat;
    const uint8_t* sv = d.data() + kSys + i * kSlot;
    const uint8_t* sp = d.data() + kSys + (6 + i) * kSlot;
    if (!slotOk(sv) && !slotOk(sp)) return "!Slot " + std::to_string(i + 1) + " is empty.";
    if (lower(displayPath(dst.extension())) != ".rdsave") dst += ".rdsave";
    std::error_code ec;
    if (!replace && fs::exists(dst, ec)) return "!An export already exists at " + displayPath(dst) + ". Choose a different file name.";
    std::vector<uint8_t> o(kRd, 0);
    memcpy(o.data(), "RDSAVE01", 8);
    o[0x0B] = (slotOk(sv) ? 1 : 0) | (slotOk(sp) ? 2 : 0);
    o[0x0F] = (uint8_t)i;
    snprintf((char*)o.data() + 0x10, 0x30, "%s", describeSlot(sv, sp).c_str());
    if (slotOk(sv)) memcpy(o.data() + 0x40, sv, kSlot);
    else memset(o.data() + 0x40, 0xFF, kSlot);
    if (slotOk(sp)) memcpy(o.data() + 0x40 + kSlot, sp, kSlot);
    else memset(o.data() + 0x40 + kSlot, 0xFF, kSlot);
    if (!writeFile(dst, o.data(), o.size(), replace)) return "!Writing " + displayPath(dst) + " failed.";
    fprintf(stderr, "fe10-saves: exported slot %d to %s\n", i + 1, displayPath(dst).c_str());
    return "Exported slot " + std::to_string(i + 1) + " to " + displayPath(dst);
}

/* from: source slot 0..5 or -1 = everything; to: target slot 0..5 */
std::string importSaves(const Source& s, int from, int to, std::string* backup) {
    if (backup) backup->clear();
    if (!s.err.empty()) return "!" + s.err;
    if (!s.full()) from = 0;
    if (from < -1 || from >= 6) return "!No source slot was selected.";
    if (s.full() && !checkDat(s.dat).empty()) return "!The source save file could not be verified.";
    if (from >= 0 && !s.has(from)) return "!The chosen slot of the import is empty.";
    if (from >= 0 && (to < 0 || to > 5)) return "!No target slot.";
    if (fe10_nand_busy()) return "!The game is saving right now. Try again.";
    const auto dir = localDir();
    std::vector<uint8_t> localBanner;
    const Source here = localSaves();
    if (here.unreadable) return "!" + here.err;
    const bool haveLocal = here.full() && here.err.empty();
    readFile(dir / kBannerName, localBanner);
    const bool validLocalBanner = localBanner.size() == kBanner && memcmp(localBanner.data(), "WIBN", 4) == 0;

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
        else if (validLocalBanner) {
            put32(dat.data() + 0x3B0, crc32(localBanner.data(), kBanner));   /* the game checks it at boot */
            blockFix(dat.data(), kSys);
        } else if (!s.banner.empty()) {
            banner = s.banner;
            put32(dat.data() + 0x3B0, crc32(banner.data(), kBanner));
            blockFix(dat.data(), kSys);
        } else
            return "!The import has no banner.bin and there is none here yet: start a new game once, then import again.";
    } else {
        if (!here.err.empty()) return "!" + localProblem(here) + " One slot cannot be imported into it, only \"all saves\".";
        if (!haveLocal) {
            if (!s.full()) return "!There is no save file here yet: start a new game once (or import all saves), then import the slot.";
            return "!There is no save file here yet: choose \"all saves\" for the first import.";
        }
        if (!validLocalBanner) return "!banner.bin is missing, damaged or could not be read in the save folder.";
        dat = here.dat;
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
    if (isDir(dir)) {
        std::error_code ec;
        const bool empty = fs::is_empty(dir, ec);
        if (ec) return "!The current saves could not be checked, so nothing was imported.";
        if (!empty) {
            if (!fe10_nand_backup("import", bk, sizeof bk) || !bk[0])
                return "!The current saves could not be backed up, so nothing was imported.";
        }
    }
    const auto backupPath = displayPath(fs::path(bk));
    if (backup) *backup = backupPath;
    std::error_code ec;
    fs::create_directories(dir, ec);
    if (ec) return "!The save folder could not be created: " + displayPath(dir);
    if (!banner.empty() && !writeFile(dir / kBannerName, banner.data(), banner.size()))
        return "!Writing banner.bin failed. No save files were replaced.";
    if (!writeFile(dir / kDatName, dat.data(), dat.size())) {
        if (banner.empty()) return "!Writing the save file failed. No save files were replaced.";
        bool restored = false;
        if (bk[0] && isFile(fs::path(bk) / kBannerName)) {
            std::vector<uint8_t> previous;
            restored = readFile(fs::path(bk) / kBannerName, previous) &&
                       writeFile(dir / kBannerName, previous.data(), previous.size());
        } else {
            restored = fs::remove(dir / kBannerName, ec);
        }
        if (restored) return "!Writing the save file failed. No save files were replaced.";
        return "!Writing the save file failed, and the original banner could not be restored. Backup: " + backupPath;
    }
    fprintf(stderr, "fe10-saves: imported %s from %s into %s (backup %s)\n",
            from < 0 ? "all saves" : ("slot " + std::to_string(from + 1) + " -> slot " + std::to_string(to + 1)).c_str(),
            displayPath(s.path).c_str(), displayPath(dir).c_str(), backupPath.c_str());
    return {};
}

std::string importSaves(const fs::path& path, int from, int to) {
    return importSaves(readSource(path), from, to);
}

namespace {
fs::file_status entryStatus(const fs::path& path, std::error_code& ec) {
    auto status = fs::symlink_status(path, ec);
    if (ec == std::errc::no_such_file_or_directory) ec.clear();
    return status;
}

bool readSaveFile(const fs::path& path, std::vector<uint8_t>& bytes, bool& present) {
    std::error_code ec;
    const auto status = entryStatus(path, ec);
    present = fs::exists(status);
    return !ec && (!present || (fs::is_regular_file(status) && readFile(path, bytes)));
}

bool matchesSaveFile(const fs::path& path, const std::vector<uint8_t>& expected, bool exists) {
    std::vector<uint8_t> bytes;
    bool present = false;
    return readSaveFile(path, bytes, present) && present == exists && bytes == expected;
}

bool backupPath(const fs::path& folder) {
    const fs::path root = fe10_nand_backup_dir();
    if (folder.parent_path() != root || folder.filename() == "." || folder.filename() == "..") return false;
    std::error_code ec;
    return fs::is_directory(fs::symlink_status(root, ec)) &&
           fs::is_directory(fs::symlink_status(folder, ec));
}
} // namespace

std::vector<fs::path> saveBackups() {
    const fs::path root = fe10_nand_backup_dir();
    std::error_code ec;
    std::vector<fs::path> folders;
    if (!fs::is_directory(fs::symlink_status(root, ec))) return folders;
    for (fs::directory_iterator it(root, ec), end; it != end && !ec; it.increment(ec)) {
        std::error_code statusError;
        if (fs::is_directory(it->symlink_status(statusError))) folders.push_back(it->path());
    }
    std::sort(folders.rbegin(), folders.rend());
    return folders;
}

RestorePreview previewRestore(const fs::path& folder) {
    RestorePreview preview;
    preview.source.path = folder;
    preview.destination = fe10_nand_local_data_dir();
    if (!backupPath(folder)) {
        preview.err = "The backup folder is unavailable.";
        return preview;
    }
    auto& source = preview.source;
    bool hasSave = false, hasBanner = false;
    if (!readSaveFile(folder / kDatName, source.dat, hasSave) || !hasSave) {
        preview.err = "The backup save is missing or unreadable.";
        return preview;
    }
    source.err = checkDat(source.dat);
    if (!source.err.empty()) {
        preview.err = source.err;
        return preview;
    }
    if (!readSaveFile(folder / kBannerName, source.banner, hasBanner) || !hasBanner ||
        source.banner.size() != kBanner || memcmp(source.banner.data(), "WIBN", 4) != 0 ||
        crc32(source.banner.data(), kBanner) != be32(source.dat.data() + 0x3B0)) {
        preview.err = "The backup needs a readable banner.bin that matches its save.";
        return preview;
    }
    for (int i = 0; i < 12; ++i) {
        const uint8_t* block = source.dat.data() + kSys + i * kSlot;
        if (!slotEmpty(block) && !slotOk(block)) {
            preview.err = "The backup contains a damaged save or battle save.";
            return preview;
        }
    }

    std::error_code ec;
    const auto status = entryStatus(preview.destination, ec);
    auto& current = preview.current;
    if (ec || (fs::exists(status) && !fs::is_directory(status)) ||
        !readSaveFile(preview.destination / kDatName, current.dat, preview.hasCurrentSave) ||
        !readSaveFile(preview.destination / kBannerName, current.banner, preview.hasCurrentBanner)) {
        preview.err = "The current save folder or files could not be checked.";
        return preview;
    }
    if (preview.hasCurrentSave) current.err = checkDat(current.dat);
    return preview;
}

std::string restoreBackup(const RestorePreview& preview, std::string* backup) {
    if (backup) backup->clear();
    if (!preview.err.empty()) return "!" + preview.err;

    static std::mutex restoreMutex;
    const std::lock_guard lock(restoreMutex);
    if (fe10_nand_busy()) return "!The game is saving right now. Try again.";
    const auto review = previewRestore(preview.source.path);
    if (!review.err.empty()) return "!" + review.err;
    if (review.source.dat != preview.source.dat || review.source.banner != preview.source.banner)
        return "!The selected backup changed. Review it and try again.";
    if (review.destination != preview.destination || review.current.dat != preview.current.dat ||
        review.current.banner != preview.current.banner || review.hasCurrentSave != preview.hasCurrentSave ||
        review.hasCurrentBanner != preview.hasCurrentBanner)
        return "!The current saves changed. Review them and try again.";

    char copy[4096] = {};
    if (!fe10_nand_backup_before_restore(copy, sizeof copy) ||
        ((review.hasCurrentSave || review.hasCurrentBanner) && !copy[0]))
        return "!The current saves could not be backed up. Restore cancelled.";
    const auto backupPathText = displayPath(fs::path(copy));
    if (backup) *backup = backupPathText;
    if (copy[0] &&
        (!matchesSaveFile(fs::path(copy) / kDatName, review.current.dat, review.hasCurrentSave) ||
         !matchesSaveFile(fs::path(copy) / kBannerName, review.current.banner, review.hasCurrentBanner)))
        return "!The current saves could not be verified in the safety backup. Restore cancelled.";

    std::error_code ec;
    fs::create_directories(review.destination, ec);
    if (ec) return "!The save folder could not be created.";
    const auto banner = review.destination / kBannerName;
    const auto dat = review.destination / kDatName;
    if (!matchesSaveFile(dat, review.current.dat, review.hasCurrentSave) ||
        !matchesSaveFile(banner, review.current.banner, review.hasCurrentBanner))
        return "!The current saves changed. Review them and try again.";
    if (!writeFile(banner, review.source.banner.data(), review.source.banner.size()))
        return "!Writing banner.bin failed. No save files were replaced.";
    if (writeFile(dat, review.source.dat.data(), review.source.dat.size())) return {};

    const bool rolledBack = review.hasCurrentBanner
        ? writeFile(banner, review.current.banner.data(), review.current.banner.size())
        : fs::remove(banner, ec);
    if (rolledBack) return "!Writing FE10_US.dat failed. No save files were replaced.";
    return "!Writing FE10_US.dat failed, and the original banner could not be restored. Backup: " + backupPathText;
}

/* Dolphin's own copy of the game's save folder */
fs::path dolphinDat() {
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
    const std::string home = h ? h : "";
    const std::string base = x && *x == '/' ? std::string(x) : home + "/.local/share";
    const std::string tail = "/Wii/title/00010000/52464545/data/" + std::string(kDatName);
    for (const std::string& c : {base + "/dolphin-emu" + tail,
                                 home + "/.var/app/org.DolphinEmu.dolphin-emu/data/dolphin-emu" + tail,
                                 home + "/.dolphin-emu" + tail})
        if (isFile(c)) return c;
    return base + "/dolphin-emu" + tail;
#else
    const char* h = getenv("HOME");
    return std::string(h ? h : "") + "/Library/Application Support/Dolphin/Wii/title/00010000/52464545/data/" + kDatName;
#endif
}

} // namespace fe10::saves
