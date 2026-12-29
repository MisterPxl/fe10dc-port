/* GameCube memory card in slot A, holding the player's Path of Radiance save (docs/port/POR_TRANSFER.md).

   When a new game starts, the Wii game looks for Path of Radiance's save file on a GameCube memory
   card in slot A (game GFEE, maker 01, file FIREEMBLEM8J, 19 blocks) and offers to carry its clear
   data over. It reads the card through the SDK's CARD functions (rJ_800799AC: probe, mount, check,
   find the file by CARDGetStatus, CARDFastOpen, one CARDReadAsync of 0x26000 bytes, close,
   unmount); the rest (the questions, the checks, the transfer) is the game's own code.

   Here the card is a read-only card that holds one file: the save the player imported on the mod
   menu's Saves page, kept as <user dir>/por_save/01-GFEE-FIREEMBLEM8J.gci (Dolphin's GCI format: the
   64-byte directory entry, then the blocks). Without that file there is no card, as before
   (CARD_RESULT_NOCARD). Asynchronous calls complete before they return; their callback runs
   synchronously (as in nand_host.cpp).

   Import sources: a .gci file (Dolphin's Memory Card Manager export, Dolphin's GCI folder, or the
   Path of Radiance port's card folder), a raw memory card image (Dolphin's MemoryCardA.USA.raw), a
   .gcs (GameShark) file, or a folder holding one of these.

   FE10_POR_SAVE=path   use this file/card/folder as the card's source instead of the imported save
                        ("off": no card)
   FE10_TRACE_CARD=1    print every CARD call */
#include "fe10/replacefile.h"

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <filesystem>
#include <mutex>
#include <string>
#include <sys/stat.h>
#include <vector>

extern "C" const char* fe10_user_dir(void);   /* settings.cpp */

namespace {
namespace fs = std::filesystem;

enum {
    CARD_READY = 0, CARD_BUSY = -1, CARD_NOCARD = -3, CARD_NOFILE = -4, CARD_IOERROR = -5,
    CARD_NOPERM = -10, CARD_LIMIT = -11, CARD_FATAL = -128,
};
constexpr uint32_t kBlock = 0x2000;
constexpr const char* kName = "FIREEMBLEM8J";
constexpr uint32_t kBlocks = 19;   /* 0x26000 bytes: the size the game reads */

typedef void (*CardCb)(int32_t chan, int32_t result);

/* CARDFileInfo (SDK, 0x14 bytes, in game memory, host order) */
struct FileInfo {
    int32_t chan, fileNo, offset, length;
    uint16_t iBlock, pad;
};
/* CARDStat (SDK, 0x6C bytes, host order) */
struct Stat {
    char fileName[32];
    uint32_t length, time;
    char gameName[4];
    char company[2];
    uint8_t bannerFormat, pad;
    uint32_t iconAddr;
    uint16_t iconFormat, iconSpeed;
    uint32_t commentAddr;
    uint32_t offsetBanner, offsetBannerTlut, offsetIcon[8], offsetIconTlut, offsetData;
};
static_assert(sizeof(FileInfo) == 0x14 && sizeof(Stat) == 0x6C, "CARD struct sizes");

uint16_t be16(const uint8_t* p) { return (uint16_t)(p[0] << 8 | p[1]); }
uint32_t be32(const uint8_t* p) { return (uint32_t)p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3]; }

bool trace() {
    static int t = -1;
    if (t < 0) t = getenv("FE10_TRACE_CARD") && *getenv("FE10_TRACE_CARD") == '1';
    return t;
}

bool readAll(const std::string& p, std::vector<uint8_t>& out, size_t max = 64u << 20) {
    FILE* f = fe10::openFile(p, "rb");
    if (!f) return false;
    out.clear();
    uint8_t buf[65536];
    size_t n;
    while ((n = fread(buf, 1, sizeof buf, f)) > 0) {
        out.insert(out.end(), buf, buf + n);
        if (out.size() > max) break;
    }
    fclose(f);
    return out.size() <= max;
}

/* directory entry of Path of Radiance's save? */
bool isPorEntry(const uint8_t* d) {
    return memcmp(d, "GFEE", 4) == 0 && memcmp(d + 4, "01", 2) == 0 && strncmp((const char*)d + 8, kName, 32) == 0;
}
bool gciOk(const std::vector<uint8_t>& g) {
    return g.size() == 0x40 + (size_t)kBlocks * kBlock && isPorEntry(g.data()) && be16(g.data() + 0x38) == kBlocks;
}

/* a raw memory card image: the PoR file as a .gci ("" = found) */
std::string fromRaw(const std::vector<uint8_t>& c, std::vector<uint8_t>& gci) {
    size_t nb = c.size() / kBlock;
    if (c.size() % kBlock || nb < 5 + kBlocks) return "not a memory card image";
    /* directory: block 1 or 2 (the one with the higher update counter), BAT: block 3 or 4 */
    auto pick = [&](size_t a, size_t b, size_t ctrOff) {
        int16_t ca = (int16_t)be16(&c[a * kBlock + ctrOff]), cb = (int16_t)be16(&c[b * kBlock + ctrOff]);
        return (int16_t)(cb - ca) > 0 ? b : a;
    };
    size_t dir = pick(1, 2, 0x1FFA), bat = pick(3, 4, 4);
    for (int i = 0; i < 127; i++) {
        const uint8_t* e = &c[dir * kBlock + i * 0x40];
        if (!isPorEntry(e)) continue;
        uint16_t first = be16(e + 0x36), len = be16(e + 0x38);
        if (len != kBlocks) return "the Path of Radiance file on this card has an unexpected size";
        gci.assign(e, e + 0x40);
        uint16_t b = first;
        for (uint16_t k = 0; k < len; k++) {
            if (b < 5 || b >= nb) return "the memory card image is damaged (block chain)";
            const uint8_t* blk = &c[b * kBlock];
            gci.insert(gci.end(), blk, blk + kBlock);
            uint16_t next = be16(&c[bat * kBlock + 0xA + (b - 5) * 2]);
            b = next;
        }
        return "";
    }
    return "no Path of Radiance save on this memory card";
}

/* any supported file or folder -> the save as .gci bytes; returns "" or the reason */
std::string loadSource(const std::string& path, std::vector<uint8_t>& gci, std::string* what) {
    std::error_code ec;
    if (fs::is_directory(path, ec)) {
        std::vector<fs::path> files;
        for (auto& de : fs::directory_iterator(path, ec)) files.push_back(de.path());
        std::sort(files.begin(), files.end());
        for (const fs::path& f : files) {
            std::string ext = f.extension().string();
            std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
            if (ext != ".gci" && ext != ".raw" && ext != ".gcp" && ext != ".gcs") continue;
            if (loadSource(f.string(), gci, what).empty()) return "";
        }
        return "no Path of Radiance save in this folder";
    }
    std::vector<uint8_t> d;
    if (!readAll(path, d)) return "cannot read the file";
    if (gciOk(d)) {
        gci = d;
        if (what) *what = "GCI save";
        return "";
    }
    /* GameShark .gcs: 0x110-byte header, then the GCI */
    if (d.size() == 0x110 + 0x40 + (size_t)kBlocks * kBlock) {
        std::vector<uint8_t> g(d.begin() + 0x110, d.end());
        if (gciOk(g)) {
            gci = g;
            if (what) *what = "GameShark save";
            return "";
        }
    }
    if (d.size() >= 0x40 && memcmp(d.data(), "GFEE", 4) == 0 && !gciOk(d)) {
        if (isPorEntry(d.data())) return "this Path of Radiance save file is incomplete or damaged";
        return "this is another Path of Radiance file, not the save (FIREEMBLEM8J)";
    }
    if (d.size() >= 0x40 && d.size() % kBlock == 0 && d.size() >= 0x80000) {
        std::string e = fromRaw(d, gci);
        if (e.empty() && what) *what = "memory card image";
        return e;
    }
    return "not a Path of Radiance save (expected a .gci file or a GameCube memory card image)";
}

/* clear data in the save, counted as the game does: of the six chapter slots (0x2000 + i * 0x4000 of
   the file data, FE8J header) the newest one per save number (+0x62, time +0x48) counts when its kind
   +0x64 is 0x20 "cleared" (rP saveCardImageValidate, rF fileMenuInheritUpdate state 0x14) */
int clearCount(const std::vector<uint8_t>& gci) {
    int best[256];
    uint32_t tm[256] = {};
    for (int& x : best) x = -1;
    for (int i = 0; i < 6; i++) {
        size_t o = 0x40 + 0x2000 + (size_t)i * 0x4000;
        if (o + 0x70 > gci.size()) break;
        const uint8_t* h = gci.data() + o;
        if (be32(h + 0x40) != 0x4645384A || be32(h + 0x44) != 0x20050201 || h[0x60] == 1) continue;
        uint32_t t = be32(h + 0x48);
        if (t > 0x100000) t = 0;
        if (best[h[0x62]] < 0 || tm[h[0x62]] < t) best[h[0x62]] = i, tm[h[0x62]] = t;
    }
    int n = 0;
    for (int k = 0; k < 5; k++)
        if (best[k] >= 0 && gci[0x40 + 0x2000 + (size_t)best[k] * 0x4000 + 0x64] == 0x20) n++;
    return n;
}

/* beside the saves (nand/), which stay in the user folder also in Linux portable mode */
std::string storeDir() {
    const char* n = getenv("FE10_NAND_DIR");
    if (n && *n) {
        std::string d = n;
        while (d.size() > 1 && (d.back() == '/' || d.back() == '\\')) d.pop_back();
        size_t sl = d.find_last_of("/\\");
        if (sl != std::string::npos) return d.substr(0, sl) + "/por_save";
    }
    return std::string(fe10_user_dir()) + "/por_save";
}
std::string storePath() { return storeDir() + "/01-GFEE-FIREEMBLEM8J.gci"; }

/* the card */
struct Card {
    std::mutex mu;
    bool mounted = false;
    int32_t result = CARD_NOCARD;
    std::vector<uint8_t> gci;   /* the file while mounted */
} gCard;

std::string sourcePath() {
    if (const char* e = getenv("FE10_POR_SAVE"); e && *e) return strcmp(e, "off") == 0 ? std::string() : std::string(e);
    return storePath();
}
bool present() {
    std::string p = sourcePath();
    if (p.empty()) return false;
    struct stat st;
    return stat(p.c_str(), &st) == 0;
}

void done(CardCb cb, int32_t chan, int32_t r) {
    gCard.result = r;
    if (cb) cb(chan, r);
}
} // namespace

extern "C" {

void fe10_CARDInit(void) {}

int32_t fe10_CARDProbeEx(int32_t chan, int32_t* memSize, int32_t* sectorSize) {
    bool on = chan == 0 && present();
    if (memSize) *memSize = on ? 16 : 0;   /* Mbit: a 251-block card */
    if (sectorSize) *sectorSize = on ? (int32_t)kBlock : 0;
    return on ? CARD_READY : CARD_NOCARD;
}

int32_t fe10_CARDGetResultCode(int32_t chan) { return chan == 0 ? gCard.result : CARD_NOCARD; }

int32_t fe10_CARDMountAsync(int32_t chan, void*, CardCb detachCb, CardCb attachCb) {
    (void)detachCb;   /* never pulled */
    std::lock_guard lk{gCard.mu};
    if (chan != 0 || !present()) {
        gCard.result = CARD_NOCARD;
        return CARD_NOCARD;
    }
    std::string err = loadSource(sourcePath(), gCard.gci, nullptr);
    if (!err.empty()) {
        /* a card with nothing the game knows on it */
        fprintf(stderr, "fe10-card: %s: %s\n", sourcePath().c_str(), err.c_str());
        gCard.gci.clear();
    }
    gCard.mounted = true;
    if (trace()) fprintf(stderr, "fe10-card: mount (%s)\n", gCard.gci.empty() ? "empty" : "Path of Radiance save");
    gCard.result = CARD_BUSY;
    done(attachCb, chan, CARD_READY);
    return CARD_READY;
}

int32_t fe10_CARDCheckAsync(int32_t chan, CardCb cb) {
    std::lock_guard lk{gCard.mu};
    if (chan != 0 || !gCard.mounted) return gCard.result = CARD_NOCARD;
    gCard.result = CARD_BUSY;
    done(cb, chan, CARD_READY);
    return CARD_READY;
}

int32_t fe10_CARDUnmount(int32_t chan) {
    std::lock_guard lk{gCard.mu};
    if (chan != 0) return CARD_NOCARD;
    gCard.mounted = false;
    gCard.gci.clear();
    gCard.result = CARD_NOCARD;
    if (trace()) fprintf(stderr, "fe10-card: unmount\n");
    return CARD_READY;
}

int32_t fe10_CARDGetStatus(int32_t chan, int32_t fileNo, void* out) {
    std::lock_guard lk{gCard.mu};
    if (chan != 0 || !gCard.mounted) return gCard.result = CARD_NOCARD;
    if (fileNo < 0 || fileNo >= 127) return gCard.result = CARD_FATAL;
    if (fileNo != 0 || gCard.gci.empty()) return gCard.result = CARD_NOFILE;
    const uint8_t* e = gCard.gci.data();
    Stat s{};
    memcpy(s.fileName, e + 8, 32);
    s.length = be16(e + 0x38) * kBlock;
    s.time = be32(e + 0x28);
    memcpy(s.gameName, e, 4);
    memcpy(s.company, e + 4, 2);
    s.bannerFormat = e[7];
    s.iconAddr = be32(e + 0x2C);
    s.iconFormat = be16(e + 0x30);
    s.iconSpeed = be16(e + 0x32);
    s.commentAddr = be32(e + 0x3C);
    /* offsets as the SDK computes them (UpdateIconOffsets); the game does not use them */
    uint32_t off = s.iconAddr;
    s.offsetBanner = (s.bannerFormat & 3) ? off : 0xFFFFFFFF;
    off += (s.bannerFormat & 3) == 1 ? 96 * 32 + 512 : (s.bannerFormat & 3) == 2 ? 96 * 32 * 2 : 0;
    s.offsetBannerTlut = (s.bannerFormat & 3) == 1 ? off - 512 : 0xFFFFFFFF;
    bool tlut = false;
    for (int i = 0; i < 8; i++) {
        int f = (s.iconFormat >> (i * 2)) & 3;
        s.offsetIcon[i] = f ? off : 0xFFFFFFFF;
        off += f == 1 ? 32 * 32 : f == 2 ? 32 * 32 * 2 : 0;
        tlut |= f == 1;
    }
    s.offsetIconTlut = tlut ? off : 0xFFFFFFFF;
    s.offsetData = off + (tlut ? 512 : 0);
    memcpy(out, &s, sizeof s);
    if (trace()) fprintf(stderr, "fe10-card: status %d: %.32s\n", fileNo, s.fileName);
    return gCard.result = CARD_READY;
}

int32_t fe10_CARDFastOpen(int32_t chan, int32_t fileNo, void* info) {
    std::lock_guard lk{gCard.mu};
    if (chan != 0 || !gCard.mounted) return gCard.result = CARD_NOCARD;
    if (fileNo != 0 || gCard.gci.empty()) return gCard.result = CARD_NOFILE;
    FileInfo fi{};
    fi.chan = chan;
    fi.fileNo = fileNo;
    fi.offset = 0;
    fi.length = (int32_t)(gCard.gci.size() - 0x40);
    fi.iBlock = 5;
    memcpy(info, &fi, sizeof fi);
    if (trace()) fprintf(stderr, "fe10-card: open %d\n", fileNo);
    return gCard.result = CARD_READY;
}

int32_t fe10_CARDClose(void* info) {
    FileInfo fi;
    memcpy(&fi, info, sizeof fi);
    fi.chan = -1;
    memcpy(info, &fi, sizeof fi);
    return CARD_READY;
}

int32_t fe10_CARDReadAsync(void* info, void* buf, int32_t length, int32_t offset, CardCb cb) {
    std::lock_guard lk{gCard.mu};
    FileInfo fi;
    memcpy(&fi, info, sizeof fi);
    if (fi.chan != 0 || !gCard.mounted) return gCard.result = CARD_NOCARD;
    if (gCard.gci.empty()) return gCard.result = CARD_NOFILE;
    if (length <= 0 || offset < 0 || (offset & 511) || (length & 511)) return gCard.result = CARD_FATAL;
    if ((size_t)offset + length > gCard.gci.size() - 0x40) return gCard.result = CARD_LIMIT;
    memcpy(buf, gCard.gci.data() + 0x40 + offset, length);
    fi.offset = offset + length;
    memcpy(info, &fi, sizeof fi);
    if (trace()) fprintf(stderr, "fe10-card: read 0x%X at 0x%X\n", length, offset);
    gCard.result = CARD_BUSY;
    done(cb, 0, CARD_READY);
    return CARD_READY;
}

/* the console's serial number is only known after a mount; the game uses it (called once, before
   any mount) as part of a random seed: no card, as before */
int32_t fe10_CARDGetSerialNo(int32_t, uint64_t*) { return CARD_NOCARD; }

/* ---- Saves page (savetransfer.cpp) */

/* import a Path of Radiance save from a file or folder (0 = not imported, 1 = imported, 2 = imported
   but without clear data); msg gets the result or the reason */
int fe10_por_import(const char* src, char* msg, int size) {
    std::vector<uint8_t> gci;
    std::string what;
    std::string err = loadSource(src, gci, &what);
    if (!err.empty()) {
        snprintf(msg, size, "%s", err.c_str());
        return 0;
    }
    std::error_code ec;
    fs::create_directories(storeDir(), ec);
    std::string tmp = storePath() + ".tmp";
    FILE* f = fe10::openFile(tmp, "wb");
    bool ok = f && fwrite(gci.data(), 1, gci.size(), f) == gci.size();
    if (f && fclose(f) != 0) ok = false;
    /* over an earlier import too (rename() would fail there on Windows) */
    if (!ok || fe10::replaceFile(tmp, storePath())) {
        fe10::removeFile(tmp);
        snprintf(msg, size, "cannot write %s", storePath().c_str());
        return 0;
    }
    snprintf(msg, size, "%s, %d clear data", what.c_str(), clearCount(gci));
    return clearCount(gci) > 0 ? 1 : 2;
}

/* 0 = no save imported, 1 = imported with clear data, 2 = imported without clear data;
   text = the date and time of its card comment */
int fe10_por_info(char* text, int size) {
    std::vector<uint8_t> g;
    if (!readAll(storePath(), g, 1u << 20) || !gciOk(g)) {
        if (size > 0) *text = 0;
        return 0;
    }
    uint32_t c = be32(g.data() + 0x3C);
    std::string s;
    if (c + 64 <= g.size() - 0x40) {
        const char* p = (const char*)g.data() + 0x40 + c;
        std::string a(p, strnlen(p, 32)), b(p + 32, strnlen(p + 32, 32));
        auto trim = [](std::string x) {
            while (!x.empty() && (x.back() == ' ' || x.back() == 0)) x.pop_back();
            return x;
        };
        s = trim(b);
        size_t n;
        while ((n = s.find("  ")) != std::string::npos) s.erase(n, 1);
        (void)a;
    }
    snprintf(text, size, "%s", s.c_str());
    return clearCount(g) > 0 ? 1 : 2;
}

/* 1 when path holds a Path of Radiance save that can be imported */
int fe10_por_probe(const char* path) {
    std::vector<uint8_t> g;
    return loadSource(path, g, nullptr).empty() ? 1 : 0;
}

int fe10_por_remove(void) {
    bool gone = false;
    fe10::fileStep([&](std::error_code& ec) { gone = fs::remove(storePath(), ec); });
    return gone ? 1 : 0;
}

const char* fe10_por_store_dir(void) {
    static std::string d;
    d = storeDir();
    return d.c_str();
}

} // extern "C"
