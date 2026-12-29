/* Chapter restart (docs/port/RESTART.md).

   Checkpoint = one save slot image (FE10ADAT, docs/formats/save.md section 4) written by the
   game's own slot serializer rS saveGameStateToStream into host memory, with the stage byte (header +0x37 =
   GameData +0x9C) the game's Save entry uses at that place: 4 = chapter start, 1 = base,
   2 = preparations. A restart is therefore the same as loading a save made there: leave the map
   like the game's own way back to the title (rA menuSelectMapReset), but send the main process to the
   label the File Menu uses after a load (0x1F); there rK gameControllerModeSwitch reads the image and enters
   the chapter at that stage.

   The save file FE10_US.dat is never written here. Checkpoints go into files of their own,
   $FE10_USER_DIR/restart/slot<N>.rst and battle<N>.rst, written together with the save slot or
   battle save they belong to, so a resumed Battle Save can still be restarted.

   The same way back into a chapter serves the checkpoints of the running map (checkpoints.cpp):
   their image is a battle save (stage 8), which gameControllerModeSwitch resumes on the map. */
#include "fe10/restart.h"
#include "fe10/checkpoints.h"
#include "fe10/rewind.h"
#include "fe10/mods.h"
#include "fe10/replacefile.h"

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <mutex>
#include <string>
#include <vector>
#include "fe10/names.h"

extern "C" {
extern uint8_t lbl_803D9A58[];   /* process pool: 0x100 x 0xB0 (+0 script, +4 cur, +0x10 loop) */
extern uint8_t lbl_803CAB38[];   /* GameData: +0x10 chapter, +0x9C stage */
extern uint8_t lbl_80429400[];   /* save header in memory (0x1070 with the PoR block) */
extern uint8_t* lbl_804CBFD0;    /* the game's 0x18000-byte slot buffer */
extern uint8_t* lbl_804CB810;    /* unit table, 0x3F0 per unit */
extern char lbl_80380928[];      /* MemStream vtable (writer) */
extern char lbl_80379288[];      /* "E_BMapPlph" */

int saveGameStateToStream(void* stream);   /* write a save slot */
int saveLoadGameStateFromGlobalStream(void);           /* read the slot in lbl_804CBFD0 */
void saveSlotHeaderWrite(void* header, void* stream);   /* write the slot header */
void fileCachePurgeMem1(void);          /* drop the map's files */
void soundSilenceAll(void);          /* reset the sound channels */
void facesReleaseAll(void);          /* drop the face loaders */
void* gameControllerSetWord60(int label);    /* next label of the main process */
void mapMainGoto(int label);     /* E_BMapMain to a label */
void nodeTableDestroyByName(const char* name);   /* end processes by name */
const char* fe10_nand_data_dir(void);
}

namespace {
constexpr size_t kSlot = 0x18000, kHeader = 0x1070;
constexpr uint32_t kPrepMapIdle = 0x150;   /* preparations: free cursor on the map (label 8) */
constexpr uint32_t kPrepScript = 0x8037E248, kPrepIdle = 0x8C;   /* preparations: the main menu is open (label 1, held by the menu) */
constexpr uint32_t kBaseScript = 0x8038B160, kBaseIdle = 0x94;    /* base menu waits (label 3) */
constexpr int kStage[FE10_RESTART_COUNT] = {2, 1, 4};

struct MemStream {   /* rD fn_80089AA8.cpp, TARGET_PC layout */
    uint8_t* base;
    uint8_t* cur;
    uint32_t size;
    uint32_t sizeHi;
    uint8_t owned;
    uint8_t pad[7];
    void* vtbl;
};
static_assert(sizeof(MemStream) == 0x28, "MemStream host layout");

struct Record {
    uint64_t playthrough = 0;
    int chapter = -1;
    std::vector<uint8_t> image[FE10_RESTART_COUNT];   /* without the 0xFF tail; empty = none */
};
std::mutex gMu;   /* the save hooks run on the game's save thread */
Record gRec;
std::vector<uint8_t> gPending;   /* image the main process is about to enter */
bool gPendingCheckpoint;         /* it is a checkpoint (checkpoints.cpp), not a restart */

bool trace() {
    static const bool t = getenv("FE10_TRACE_RESTART") != nullptr;
    return t;
}
uint64_t playthrough() {
    uint64_t v;
    memcpy(&v, lbl_80429400 + 0x10, 8);
    return v;
}
int chapter() { return lbl_803CAB38[0x10]; }
/* kind of game in the options word (+0x44, gameDataSettingsPtr): 0 = story, 1 = trial map (gameControllerModeSwitch), 2 = versus;
   only the story has saves. Not +0x40: that is the Path of Radiance transfer word. */
bool trial() { return (lbl_80429400[0x44] & 3) != 0; }
bool current() { return gRec.playthrough == playthrough() && gRec.chapter == chapter(); }

uint32_t be32(const uint8_t* p) { return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3]; }
uint64_t be64(const uint8_t* p) { return (uint64_t)be32(p) << 32 | be32(p + 4); }
void put32(uint8_t* p, uint32_t v) { p[0] = (uint8_t)(v >> 24), p[1] = (uint8_t)(v >> 16), p[2] = (uint8_t)(v >> 8), p[3] = (uint8_t)v; }
/* CRC-32 of a buffer with the 4 bytes at `skip` taken as zero (the slot's own CRC field) */
uint32_t crc32(const uint8_t* p, size_t n, size_t skip = (size_t)-8) {
    uint32_t c = 0xFFFFFFFF;
    for (size_t i = 0; i < n; i++) {
        c ^= i - skip < 4 ? 0 : p[i];
        for (int k = 0; k < 8; k++) c = c & 1 ? c >> 1 ^ 0xEDB88320 : c >> 1;
    }
    return ~c;
}
bool slotImage(const uint8_t* p, size_t n) { return n > 0x1060 && n <= kSlot && !memcmp(p, "FE10ADAT", 8); }
void trim(std::vector<uint8_t>& v) {
    while (!v.empty() && v.back() == 0xFF) v.pop_back();
}

/* ---- files ---- */
std::filesystem::path recordPath(int slot, bool battle) {
    return std::filesystem::path(fe10_user_dir()) / "restart" / ((battle ? "battle" : "slot") + std::to_string(slot + 1) + ".rst");
}
std::vector<uint8_t> readFile(const std::filesystem::path& p, long long at = 0, size_t max = (size_t)-1) {
    std::vector<uint8_t> v;
    std::error_code ec;
    long long size = (long long)std::filesystem::file_size(p, ec);
    if (ec || size <= at) return v;
    FILE* f = fe10::openFile(p.string(), "rb");
    if (!f) return v;
    v.resize(std::min<size_t>((size_t)(size - at), max));
    if (fseek(f, (long)at, SEEK_SET) || fread(v.data(), 1, v.size(), f) != v.size()) v.clear();
    fclose(f);
    return v;
}
/* "RDRSTRT1", playthrough u64, chapter u32, 3 x length u32, CRC of the images u32, images */
constexpr size_t kFileHeader = 8 + 8 + 4 + 4 * FE10_RESTART_COUNT + 4;
void writeRecord(const Record& r, int slot, bool battle) {
    std::filesystem::path p = recordPath(slot, battle), tmp = p;
    tmp += ".tmp";
    std::vector<uint8_t> v(kFileHeader);
    memcpy(v.data(), "RDRSTRT1", 8);
    put32(v.data() + 8, (uint32_t)(r.playthrough >> 32));
    put32(v.data() + 12, (uint32_t)r.playthrough);
    put32(v.data() + 16, (uint32_t)r.chapter);
    for (int i = 0; i < FE10_RESTART_COUNT; i++) {
        put32(v.data() + 20 + 4 * i, (uint32_t)r.image[i].size());
        v.insert(v.end(), r.image[i].begin(), r.image[i].end());
    }
    put32(v.data() + kFileHeader - 4, crc32(v.data() + kFileHeader, v.size() - kFileHeader));
    std::error_code ec;
    std::filesystem::create_directories(p.parent_path(), ec);
    FILE* f = fe10::openFile(tmp.string(), "wb");
    bool ok = f && fwrite(v.data(), 1, v.size(), f) == v.size();
    if (f) ok = fclose(f) == 0 && ok;
    if (ok) ec = fe10::replaceFile(tmp, p);
    if (!ok || ec) fprintf(stderr, "fe10-restart: could not write %s\n", p.string().c_str());
}
bool readRecord(Record& r, int slot, bool battle) {
    std::vector<uint8_t> v = readFile(recordPath(slot, battle));
    if (v.size() < kFileHeader || memcmp(v.data(), "RDRSTRT1", 8)) return false;
    if (be32(v.data() + kFileHeader - 4) != crc32(v.data() + kFileHeader, v.size() - kFileHeader)) return false;
    Record n;
    n.playthrough = be64(v.data() + 8);
    n.chapter = (int)be32(v.data() + 16);
    size_t at = kFileHeader;
    for (int i = 0; i < FE10_RESTART_COUNT; i++) {
        size_t len = be32(v.data() + 20 + 4 * i);
        if (len > v.size() - at) return false;
        if (len && !slotImage(v.data() + at, len)) return false;
        n.image[i].assign(v.begin() + (long long)at, v.begin() + (long long)(at + len));
        at += len;
    }
    r = std::move(n);
    return true;
}
/* A Battle Save from before this feature (or an imported one) has no checkpoint file. The save
   slot it belongs to often still holds a save of the same chapter: use that (read only). */
void fromSaveSlot(int slot) {
    if (slot < 0 || slot >= 6) return;
    std::vector<uint8_t> v = readFile(std::filesystem::path(fe10_nand_data_dir()) / "FE10_US.dat", 0x4000 + (long long)slot * kSlot, kSlot);
    if (v.size() != kSlot || !slotImage(v.data(), v.size()) || be32(v.data() + 0x18) != crc32(v.data(), kSlot, 0x18)) return;
    if (be64(v.data() + 0x10) != playthrough() || v[0x36] != chapter() || v[0x31]) return;
    int point = v[0x37] == 1 || v[0x37] == 12 ? FE10_RESTART_BASE : v[0x37] == 2 || v[0x37] == 13 ? FE10_RESTART_PREP
              : v[0x37] == 3 || v[0x37] == 4 || v[0x37] == 9 ? FE10_RESTART_START : -1;
    if (point < 0 || !gRec.image[point].empty()) return;
    trim(v);
    gRec.image[point] = std::move(v);
    fprintf(stderr, "fe10-restart: checkpoint %d taken from save slot %d\n", point, slot + 1);
}

/* The chapter of a loaded checkpoint can be another one than the running one: the restart points
   stored with any save of it (gMu held) */
void recordOfCheckpoint() {
    if (current()) return;
    for (int i = 0; i < 12; i++) {
        Record r;
        if (readRecord(r, i % 6, i < 6) && r.playthrough == playthrough() && r.chapter == chapter()) {
            gRec = std::move(r);
            return;
        }
    }
    gRec = Record{};
    gRec.playthrough = playthrough();
    gRec.chapter = chapter();
    for (int i = 0; i < 6; i++) fromSaveSlot(i);
}
/* The game's save slot a checkpoint goes on with: the next Battle Save is written there without a
   question, so it must not be a slot with another playthrough. The checkpoint's own slot if it
   still holds this playthrough, else another one that does, else an empty one, else one without a
   Battle Save of its own. */
int saveSlotFor(uint64_t pt, int own) {
    std::vector<uint8_t> d = readFile(std::filesystem::path(fe10_nand_data_dir()) / "FE10_US.dat");
    if (d.size() < 0x4000 + 12 * kSlot) return own;
    int state[6];   /* 0 = empty, 1 = this playthrough, 2 = another one */
    bool battle[6] = {};
    for (int i = 0; i < 6; i++) {
        state[i] = 0;
        for (int k = 0; k < 2; k++) {
            const uint8_t* p = d.data() + 0x4000 + (size_t)(i + 6 * k) * kSlot;
            if (k && !memcmp(p, "FE10ADAT", 8)) battle[i] = true;
            if (!memcmp(p, "FE10ADAT", 8)) state[i] = std::max(state[i], be64(p + 0x10) == pt ? 1 : 2);
        }
    }
    if (own >= 0 && own < 6 && state[own] < 2) return own;
    for (int want = 1; want >= 0; want--)
        for (int i = 0; i < 6; i++)
            if (state[i] == want) return i;
    if (own >= 0 && own < 6 && !battle[own]) return own;
    for (int i = 0; i < 6; i++)
        if (!battle[i]) return i;
    return own;
}

/* ---- restart points ---- */
/* everything the player can change in the two menus: units with their items, gold, bonus EXP */
uint64_t signature() {
    uint64_t h = 1469598103934665603ULL;
    auto mix = [&](const uint8_t* p, size_t n) { while (n--) h = (h ^ *p++) * 1099511628211ULL; };
    mix(lbl_803CAB38 + 0x10, 1);
    mix(lbl_803CAB38 + 0x18, 0x18);
    for (int i = 0; lbl_804CB810 && i < 0xFE; i++) mix(lbl_804CB810 + (size_t)i * 0x3F0 + 0xEC, 0x3F0 - 0xEC);
    return h;
}
/* the running game as a save slot (0x18000 bytes, 0xFF behind the end); stage < 0: a battle save */
bool writeImage(std::vector<uint8_t>& v, int stageByte) {
    v.assign(kSlot, 0xFF);
    static uint8_t hdr[kHeader];
    memcpy(hdr, lbl_80429400, kHeader);   /* the writer stamps header fields; keep them */
    uint8_t stage = lbl_803CAB38[0x9C];
    lbl_80429400[0x31] = stageByte < 0;
    if (stageByte < 0) lbl_80429400[0x32] = lbl_80429400[0x30];   /* as rS saveJobWriteSuspend */
    else lbl_803CAB38[0x9C] = (uint8_t)stageByte;
    MemStream w{};
    w.vtbl = lbl_80380928;
    w.base = w.cur = v.data();
    w.size = (uint32_t)kSlot;
    saveGameStateToStream(&w);
    lbl_803CAB38[0x9C] = stage;
    memcpy(lbl_80429400, hdr, kHeader);
    return (size_t)(w.cur - w.base) <= kSlot && slotImage(v.data(), kSlot);
}
void capture(int point) {
    if (trial() || !lbl_804CB810) return;
    std::vector<uint8_t> v;
    if (!writeImage(v, kStage[point])) {
        fprintf(stderr, "fe10-restart: checkpoint %d failed\n", point);
        return;
    }
    trim(v);
    std::lock_guard lk{gMu};
    if (!current() || point == FE10_RESTART_START) {
        gRec = Record{};
        gRec.playthrough = playthrough();
        gRec.chapter = chapter();
    }
    if (trace()) fprintf(stderr, "fe10-restart: checkpoint %d, chapter %d, %zu bytes, state %016llx\n", point, gRec.chapter, v.size(), (unsigned long long)signature());
    if (static const char* t = getenv("FE10_TRACE_RESTART"); t && atoi(t) >= 2) {   /* keep every image for comparison */
        static int n;
        const char* d = getenv("FE10_USER_DIR");
        char name[512];
        snprintf(name, sizeof name, "%s/restart-trace-%03d-point%d.bin", d ? d : ".", n++, point);
        if (FILE* f = fopen(name, "wb")) fwrite(v.data(), 1, v.size(), f), fclose(f);
    }
    gRec.image[point] = std::move(v);
}
bool idleAt(uint32_t script, uint32_t at) {
    for (int i = 0; i < 0x100; i++) {
        const uint32_t* p = (const uint32_t*)(lbl_803D9A58 + i * 0xB0);
        if (p[0] == script) return p[1] - p[0] == at && (p[4] || at == kPrepIdle);
    }
    return false;
}
/* takes the checkpoint a few frames after the menu starts to wait (again) and after a change */
struct Watch {
    int point, idle;
    uint64_t sig;
    void step(bool now) {
        if (!now) {
            idle = 0;
            return;
        }
        if (++idle < 4 || idle % 4) return;
        uint64_t s = signature();
        if (idle == 4 || s != sig) capture(point);
        sig = s;
    }
};
/* the game's way from the map to the title (rA menuSelectMapReset), but to the label after a load */
void leaveMap() {
    soundSilenceAll();
    facesReleaseAll();
    gameControllerSetWord60(0x1F);
    mapMainGoto(6);
    nodeTableDestroyByName(lbl_80379288);
}
Watch gBase{FE10_RESTART_BASE, 0, 0}, gPrep{FE10_RESTART_PREP, 0, 0};
}  // namespace

extern "C" {
void fe10_restart_chapter_start(void) { capture(FE10_RESTART_START); }

void fe10_restart_dispatch(void) {
    if (!gPending.empty()) {
        fileCachePurgeMem1();
        memset(lbl_804CBFD0, 0xFF, kSlot);
        memcpy(lbl_804CBFD0, gPending.data(), gPending.size());
        gPending.clear();
        saveLoadGameStateFromGlobalStream();   /* gameControllerModeSwitch reads the stage from the header and the rest itself */
        fprintf(stderr, "fe10-restart: entering chapter %d, stage %d\n", chapter(), lbl_80429400[0x37]);
        if (gPendingCheckpoint) {
            gPendingCheckpoint = false;
            std::lock_guard lk{gMu};
            recordOfCheckpoint();
            fe10_checkpoint_loaded();
        }
        return;
    }
    /* loaded in the File Menu: the checkpoints that were stored with this save */
    int slot = (int8_t)lbl_80429400[0x30];
    bool battle = lbl_80429400[0x37] == 8;
    std::lock_guard lk{gMu};
    if (!readRecord(gRec, slot, battle) || !current()) {
        gRec = Record{};
        gRec.playthrough = playthrough();
        gRec.chapter = chapter();
    }
    if (battle) fromSaveSlot(slot);
    if (trace())
        fprintf(stderr, "fe10-restart: loaded %s %d, chapter %d: prep %zu base %zu start %zu\n", battle ? "battle save" : "slot",
                slot + 1, chapter(), gRec.image[0].size(), gRec.image[1].size(), gRec.image[2].size());
}

void fe10_restart_saved(int slot, int battle) {
    if (slot < 0 || slot >= 6) return;
    std::lock_guard lk{gMu};
    if (current()) {
        writeRecord(gRec, slot, battle != 0);
    } else {   /* a save of another chapter: the old file no longer belongs to it */
        fe10::removeFile(recordPath(slot, battle != 0));
    }
}
void fe10_restart_copied(int from, int to) {
    if (from < 0 || from >= 6 || to < 0 || to >= 6 || from == to) return;
    fe10::removeFile(recordPath(to, false));
    fe10::fileStep([&](std::error_code& ec) { std::filesystem::copy_file(recordPath(from, false), recordPath(to, false), ec); });
}

void fe10_restart_frame(void) {
    if (trace()) {   /* where the two menus stand */
        static uint32_t last[2];
        for (int i = 0; i < 0x100; i++) {
            const uint32_t* p = (const uint32_t*)(lbl_803D9A58 + i * 0xB0);
            int k = p[0] == kBaseScript ? 0 : p[0] == kPrepScript ? 1 : -1;
            if (k < 0 || last[k] == p[1] - p[0]) continue;
            last[k] = p[1] - p[0];
            fprintf(stderr, "fe10-restart: %s menu at +%#x loop %#x\n", k ? "preparations" : "base", last[k], p[4]);
        }
    }
    gBase.step(idleAt(kBaseScript, kBaseIdle));
    /* the fight can also be started from the map view, without the main menu in between */
    gPrep.step(idleAt(kPrepScript, kPrepIdle) || idleAt(kPrepScript, kPrepMapIdle));
}

int fe10_ironman_active(void);   /* ironman.cpp */
int fe10_restart_have(int point) {
    if (fe10_ironman_active()) return 0;
    std::lock_guard lk{gMu};
    return point >= 0 && point < FE10_RESTART_COUNT && !trial() && current() && !gRec.image[point].empty();
}
int fe10_restart_ready(void) { return fe10_map_free_cursor() && gPending.empty(); }

/* From fe10_restart_go to fe10_restart_dispatch the map's processes are already gone, but the pass
   of the water height map (mapWaterReflectionRender) still runs: it cleared half the picture to the map's
   background colour, which the terrain otherwise covers (1-9: an orange block for two frames). */
int fe10_restart_leaving(void) { return !gPending.empty(); }

int fe10_restart_go(int point) {
    if (!fe10_restart_ready() || !fe10_restart_have(point)) return 0;
    std::vector<uint8_t> v;
    {
        std::lock_guard lk{gMu};
        v = gRec.image[point];
    }
    /* From the running game: save counter, slot and the player's options (all but the three
       per-chapter bits 0x38 of the first word), as the game would write them now */
    uint8_t now[0x1100];
    memset(now, 0xFF, sizeof now);
    MemStream w{};
    w.vtbl = lbl_80380928;
    w.base = w.cur = now;
    w.size = sizeof now;
    saveSlotHeaderWrite(lbl_80429400, &w);
    uint8_t chapterBits = v[0x43] & 0x38;
    memcpy(v.data() + 0x1C, now + 0x1C, 4);
    v[0x30] = now[0x30];
    memcpy(v.data() + 0x40, now + 0x40, 0x20);
    v[0x43] = (uint8_t)((v[0x43] & ~0x38) | chapterBits);
    gPending = std::move(v);
    gPendingCheckpoint = false;
    fprintf(stderr, "fe10-restart: restart chapter %d from point %d\n", chapter(), point);
    leaveMap();
    return 1;
}
}

bool fe10_restart_image(std::vector<uint8_t>& out) {
    if (trial() || !lbl_804CB810 || !writeImage(out, -1)) return false;
    put32(out.data() + 0x18, crc32(out.data(), kSlot, 0x18));   /* a whole battle save, as in the save file */
    trim(out);
    return true;
}
bool fe10_restart_image_ok(const std::vector<uint8_t>& v) {
    return slotImage(v.data(), v.size()) && v[0x31] == 1 && v[0x37] == 8;
}
void fe10_restart_checkpoint(std::vector<uint8_t> v) {
    const uint32_t count = std::max(be32(v.data() + 0x1C), *(const uint32_t*)(lbl_80429400 + 0x1C));
    const int own = (int8_t)v[0x30], slot = saveSlotFor(be64(v.data() + 0x10), own);
    put32(v.data() + 0x1C, count);
    v[0x30] = v[0x32] = (uint8_t)slot;
    gPending = std::move(v);
    gPendingCheckpoint = true;
    fprintf(stderr, "fe10-restart: checkpoint of chapter %d, save slot %d (was %d)\n", gPending[0x36], slot + 1, own + 1);
}
void fe10_restart_checkpoint_from_cursor(std::vector<uint8_t> v) {
    fe10_restart_checkpoint(std::move(v));
    leaveMap();
}
