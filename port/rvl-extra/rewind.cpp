/* Rewind (docs/port/REWIND.md): snapshots of the chapter state at every free map
   cursor of the player phase, restored in place on the running map.

   Snapshot = the game's own in-memory state stream, the one the tutorial demo saves and restores
   the chapter with (rD scriptAllPush / scriptAllPop): rS gameSnapshotWrite writes the save header, BMST
   (game data, flags, turn, gold), UNIP (all 254 unit records: position, HP, EXP, items with
   uses, flags), SOKO (convoy), FGPT, the tile table (opened doors, chests, villages), RELD/KZND
   (support and bond points), MIND (AI state) and the event flags; gameSnapshotRead reads it back.
   It is the suspend-save layout minus the ID tables, so it only works inside one boot, which is
   all a rewind needs. The game's RNG (lbl_804CB5D0) is not part of it: it is kept with the
   snapshot and put back only with [rewind] rng = same.

   Restore = what the demo's restore and its unit rebuild do (scriptAllPop, scriptUnitsPop): drop the
   unit map objects (unitsStopModelsAllArmies), read the stream, apply the options record, rebuild the map
   layers (mapUnitsAndFogRefresh: unit grid, move/attack areas, danger zone marks), create the unit map
   objects again (unitsStartModelsActiveArmies) and place them (unitsRefreshMapPositionsActiveArmies). The player phase process keeps
   waiting on its free cursor (E_BMapPlph label 1) and simply continues with the older state.

   View: while the rewind window is open the map itself shows the selected moment. That is the same
   restore without its lasting parts (random numbers, mod state, music, the use); the present is
   kept in gPresent and put back when the window is left without a choice.

   When: only while E_BMapPlph waits on its free cursor (cur = script + 0x2C), the phase is the
   player's, no move range, command menu, map menu, battle or conversation is up. A new snapshot
   is taken there when the units (game part of every record, +0xEC..+0x3F0), the turn or the
   phase changed since the newest one and stayed unchanged for a few frames: after every action
   (move + wait, attack, item, trade, ...) and at the start of every player phase.

   Per-chapter counter: $FE10_USER_DIR/rewind_uses.txt, one line per (playthrough id of the save
   header, chapter). A battle map that starts fresh (the map process E_BMapMain appears without
   a suspend having been resumed) sets it to 0; resuming a suspend (rT mapMainResumeFromSuspend calls
   fe10_rewind_map_start) keeps it, so loading a battle save does not give the uses back. */
#include "fe10/rewind.h"
#include "fe10/checkpoints.h"
#include "fe10/mods.h"
#include "fe10/replacefile.h"

#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <map>
#include <mutex>
#include <string>
#include <algorithm>
#include <utility>
#include <vector>
#include "fe10/names.h"

/* map objects (syncScenery) */
extern "C" { void mapObjEffectDismiss(void*, int); void sceneryEntryAnimClampZero(uint8_t*); void sceneryEntrySetVisible(void*, int); void sceneryEntrySetAlpha(uint8_t*, uint8_t); void sceneryEntryCloseInstant(void*, int);
void fireSceneryStop(int, int, int, void*); int sceneryCollectEntriesAtPoint(void*, int, int, uint32_t, uint32_t, void**); void sceneryEntriesApplyOnLoad(void*); }
extern "C" { extern int lbl_804CA7B4, lbl_804CA7B8, lbl_804CA6FC, lbl_804CA700, lbl_804CA340, lbl_804CA344; }
/* state of the game's sort (which of equal AI units acts first): without it the same action does not give the
   same enemy phase. The original saves none of it */
static int* const kSortState[6] = {&lbl_804CA7B4, &lbl_804CA7B8, &lbl_804CA6FC, &lbl_804CA700, &lbl_804CA340, &lbl_804CA344};
extern "C" {
extern uintptr_t fe10_win;
extern uint8_t lbl_803D9A58[];   /* rJ process pool: 0x100 x 0xB0 (script +0, cur +4, Wii addresses) */
extern uint8_t lbl_803CAB38[];   /* GameData: +0x10 chapter, +0x11 phase side, +0x12 turn,
                                    +0x934/+0x938 cursor tile (f32) */
extern uint8_t lbl_80429400[];   /* save header in memory (0x1070 with the PoR block), +0x10 playthrough id */
extern uint8_t lbl_803EC898[];   /* map grids */
extern uint32_t lbl_804CB700;    /* map flags; 0x400 = a unit's move range is shown */
extern uint8_t* lbl_804CB618;    /* chapter state saved by a tutorial demonstration (rD scriptAllPush, freed
                                    by scriptSFXPlay's restore): set while a demo map replaces the chapter */
extern uint8_t lbl_804181AC[];   /* Talk state; +0 its proc (0 = no conversation) */
extern uint16_t lbl_804CB5D0[3]; /* game RNG state (rD fn_80089AA8.cpp) */
extern uint8_t* lbl_804CB810;    /* unit table (host pointer), 0x3F0 per unit */
extern char lbl_80380928[];      /* MemStream vtable (writer) */
extern char lbl_80380940[];      /* MemStream vtable (destroyed) */

extern void* fe10_snd_sPoolA[4];  /* BGM player pool (host pointers, game_cxx.cpp): +0x0C config (Wii
                                     address), whose first word is the label (big-endian Wii pointer) */
extern void* fe10_snd_sPoolD[4];
int soundBgmFindByName(const char* name); /* pool A slot holding NAME ready and playing, else -1 */
int soundBgmStartInSlot(int slot, const char* name, float ms);   /* play NAME into pool A slot (fade-in ms) */
void soundBgmStopInSlot(int slot, float ms);   /* stop the player of pool A slot (fade-out ms) */
void soundEnvVolumeRamp(int ch, float to, float ms);   /* channel fader B: fade to TO over ms */
uint8_t* gameDataCurrentChapterRecord(void* gameData);   /* chapter record */
const char* soundMapBgmSlotFind(uint8_t* chap, int side);   /* the chapter's event theme for a phase side */
float* soundBgmRampGet(signed char ch);   /* channel fader A (SndFader: t, frames, cur, from, to) */
float* soundEnvRampGet(signed char ch);   /* channel fader B */
char* messageTextResolve(const char* s);   /* message text of an id string (MPID_...) */
int gameSnapshotWrite(void* stream);   /* write the in-memory state stream (with MIND) */
int gameSnapshotRead(void* stream);   /* read it */
void streamInitRead(void* stream, void* buf);   /* reader on buf */
void unitsStopModelsAllArmies(void);          /* remove the map objects of all units */
void unitsStartModelsActiveArmies(void);          /* create the map objects of the deployed units */
void unitsRefreshMapPositionsActiveArmies(void);          /* place them */
void mapUnitsAndFogRefresh(void* map);     /* rebuild the unit layers and the marked danger area */
void* gameDataSettingsPtr(void* gameData);   /* options record */
void optionsApplyAll(void* options); /* apply the options */
void mapCursorSetTilePos(void* gameData, float x, float y);   /* cursor + camera onto a tile */
void cameraSnapFocusAndEye(void);          /* camera follows */
void* cameraGetActive(void);               /* map camera: +0x04..+0x6C position, zoom tier, limits, offsets */
int gameEndFlagsDispatch(void);            /* ends the map when gf_gameover / gf_complete is set */
int scriptSet(const char* name);           /* script command set("NAME") */
/* map scenery (rK script commands, docs/port/REWIND.md "Scenery") */
int scriptInstantDoorOpen(int x, int y);   /* InstantDoorOpen */
int scriptInstantDoorClose(int x, int y);   /* InstantDoorClose */
int scriptInstantRoofOpen(int x, int y);   /* InstantRoofOpen */
int scriptInstantRoofClose(int x, int y);   /* InstantRoofClose */
void* sceneryRootGet(void);         /* current map */
void* sceneryFindEntryByFlags(void* map, int x, int y, int kind, int mask);   /* map object at a tile */
void sceneryEntryApplyAction(void* obj, void* parent, int k);   /* object animation; 3 = start (closed), 4 = end (open) */
extern uint8_t lbl_803CB770[];   /* map object list ("traps"): +0 entries (32-bit), +4 count; 8 bytes
                                    each {s8 x, s8 y, u8 type, ...}; 0x21 door open, 0x22 roof open,
                                    0x23 chest open */
}

namespace {
void (*gNotify)(const char*, int warn);   /* rewind_ui.cpp: shows a message window */
bool gGameOver;     /* a Game Over was caught: rewind to the newest snapshot at the next free cursor */
int gGameOverWait;   /* frames on the free cursor since then */
bool gAccepted;      /* the player takes the Game Over: do not catch it again */
int (*gAsk)(void);   /* rewind_ui.cpp: opens the window for a caught Game Over; 0 = nobody can answer */
void notify(const char* t, int warn = 0) {
    fprintf(stderr, "fe10-rewind: %s\n", t);
    if (gNotify) gNotify(t, warn);
}
/* host MemStream (rD fn_80089AA8.cpp, TARGET_PC layout) */
struct MemStream {
    uint8_t* base;
    uint8_t* cur;
    uint32_t size;
    uint32_t sizeHi;
    uint8_t owned;
    uint8_t pad[7];
    void* vtbl;
};
static_assert(sizeof(MemStream) == 0x28, "MemStream host layout");

constexpr uint32_t kBMapMain = 0x80379FA8, kPlph = 0x8037DB60;
constexpr uint32_t kPlphFreeCursor = 0x2C;   /* E_BMapPlph: after the yield of label 1 */
constexpr uint32_t kBusy[] = {
    0x8037AF80,   /* E_BattleSeq */
    0x8037A1E8,   /* E_BMapMenuSeq */
    0x803863E8,   /* E_MoveLimitView */
    0x80379448,   /* E_CmdPlate */
    0x8038224C,   /* E_BMainSeq2 */
};
constexpr size_t kStreamSize = 0x18000, kHeaderSize = 0x1070, kMaxSnaps = 256;
constexpr int kStableFrames = 8;

/* what the step descriptions need to know about a unit (unit record: +0xEC person, +0xF4 army,
   +0x102/+0x103 tile, +0x10C bit 0 "has acted", +0x114 HP, +0xFE/+0xFF level/EXP, 7 item slots of
   0x28 bytes from +0x1BC, first word = item) */
struct UInfo {
    uint32_t person = 0;
    int8_t x = 0, y = 0, hp = 0;
    uint8_t acted = 0, lv = 0, exp = 0;
    int8_t side = -1;
    uint32_t item[7] = {};
    uint64_t use[7] = {};
};

/* Named-flag set of GameData (+0x144: 0x80 names as Wii pointers, 0x80 hashes, then the value
   bits). The stream carries only the bits: the names are what the chapter script registered at
   map start (talk/visit event conditions, set() names), so they are kept with the snapshot. */
constexpr size_t kFlagNames = 0x144, kFlagNamesSize = 0x400;

struct Snap {
    std::vector<uint8_t> data;
    uint8_t flagNames[kFlagNamesSize];
    uint16_t rng[3];
    int sort[6];
    uint64_t sig;
    uint64_t core;   /* signature(true) */
    int turn;
    int action;   /* 0 = start of the player phase, else the n-th action of that phase */
    std::string what;    /* "Edward attacked Bandit": the step that led to this state */
    int actor = -1;      /* unit slot that did it, -1 = none */
    std::string label;   /* "Turn 2 · Edward attacked Bandit" */
    std::vector<UInfo> units;
    std::vector<uint64_t> objs;   /* captureObjects(), for the step's name */
    std::string bgm[4];   /* labels of the pool A players that were playing ("" = none) */
    float duck = 1.0f;    /* channel fader B 6 target (lowered while a death theme plays) */
    std::vector<std::vector<uint8_t>> extra;   /* fe10_rewind_add_state: one blob per registration */
};

std::vector<Snap> gRing;
bool gMap;               /* E_BMapMain ran last frame */
uint64_t gLastSig;
int gStable;
bool gReady;
bool gResumed;           /* mapMainResumeFromSuspend resumed a suspend for the map about to appear */
bool gRestored;          /* the newest snapshot was just restored: adopt the signature the
                            rebuilt state has (runtime-only unit fields may differ) */
std::string gEmpty;
/* the last action of a phase: the phase ends at once, so no snapshot follows it. Its name is taken the
   moment the unit has acted (watchLastAction) and goes to the next step */
std::string gLast;
int gLastActor = -1;
/* the rewind window is open (fe10_rewind_view_*) */
bool gViewing, gViewOver;   /* gViewOver: opened by a caught Game Over */
Snap gPresent;
int gShown;                 /* point the map shows now */
float gHomeX, gHomeY;       /* cursor tile before */
void mapStart(bool resume);
int restoreTo(int i, bool force);

/* ---- per-chapter uses ---- */
std::mutex gUsesMu;
std::map<std::pair<uint64_t, int>, int> gUses;
bool gUsesLoaded;

std::string usesPath() { return std::string(fe10_user_dir()) + "/rewind_uses.txt"; }
void loadUses() {
    if (gUsesLoaded) return;
    gUsesLoaded = true;
    FILE* f = fe10::openFile(usesPath(), "r");
    if (!f) return;
    unsigned long long pt;
    int ch, n;
    while (fscanf(f, "%llx %d %d", &pt, &ch, &n) == 3) gUses[{(uint64_t)pt, ch}] = n;
    fclose(f);
}
void saveUses() {
    std::string p = usesPath(), tmp = p + ".tmp";
    FILE* f = fe10::openFile(tmp, "w");
    if (!f) return;
    for (auto& [k, n] : gUses)
        if (n > 0) fprintf(f, "%016llx %d %d\n", (unsigned long long)k.first, k.second, n);
    fclose(f);
    fe10::replaceFile(tmp, p);
}
std::pair<uint64_t, int> chapterKey() {
    uint64_t pt;
    memcpy(&pt, lbl_80429400 + 0x10, 8);
    return {pt, lbl_803CAB38[0x10]};
}

/* ---- game state ---- */
const uint8_t* procFind(uint32_t script) {
    const uint8_t* pool = lbl_803D9A58;
    for (int i = 0; i < 0x100; i++) {
        const uint8_t* p = pool + i * 0xB0;
        if (*(const uint32_t*)p == script) return p;
    }
    return nullptr;
}
int blockReason() {   /* 0 = free map cursor; else why not (FE10_TRACE_REWIND=2) */
    if (lbl_803CAB38[0x11] != 0) return 1;                /* not the player's phase */
    const uint8_t* p = procFind(kPlph);
    if (!p) return 2;
    const uint32_t* w = (const uint32_t*)p;
    if (w[1] - w[0] != kPlphFreeCursor) return 3;
    if (lbl_804CB700 & 0x400) return 4;                   /* move range shown */
    if (*(const uint32_t*)lbl_804181AC) return 5;         /* conversation */
    if (lbl_804CB618) return 6;                          /* tutorial demonstration map (1-8 doors demo): its
                                                            states must not mix with the chapter's */
    for (size_t i = 0; i < sizeof kBusy / sizeof kBusy[0]; i++)
        if (procFind(kBusy[i])) return 10 + (int)i;
    return 0;
}
bool freeCursor() {
    int r = blockReason();
    static int last = -1;
    static const char* tr = getenv("FE10_TRACE_REWIND");
    if (tr && atoi(tr) >= 2 && r != last) {
        const uint8_t* p = procFind(kPlph);
        fprintf(stderr, "fe10-rewind: cursor block %d turn %d (plph +%#x)\n", r, lbl_803CAB38[0x12], p ? ((const uint32_t*)p)[1] - ((const uint32_t*)p)[0] : 0);
        last = r;
    }
    return r == 0;
}
/* core = false: every byte of the game part of the unit records. core = true: without the flag
   words +0x108..+0x10F except the "has acted" bit (+0x10C bit 0): fog of war and other map
   systems flip bits there on their own on the free cursor (an enemy that came into sight gets
   +0x10C 0x40 cleared at once and 0x200 a few frames later). A change that only the full
   signature sees refreshes the newest snapshot instead of adding a step. */
/* ---- music (pool A = BGM players) ---- */
static uint32_t be32(const uint8_t* p) { return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3]; }
const char* playerLabel(void* obj) {
    if (!obj) return nullptr;
    uint32_t cfg = *(const uint32_t*)((const uint8_t*)obj + 0x0C);
    if (!cfg) return nullptr;
    uint32_t name = be32((const uint8_t*)(fe10_win + cfg));
    return name ? (const char*)(fe10_win + name) : nullptr;
}
std::string musicState() {
    std::string o;
    char b[96];
    for (int i = 0; i < 4; i++) {
        const char* n = playerLabel(fe10_snd_sPoolA[i]);
        snprintf(b, sizeof b, "A%d=%s%s ", i, n ? n : "-", n && soundBgmFindByName(n) < 0 ? "(idle)" : "");
        o += b;
    }
    for (int i = 0; i < 4; i++) {
        const char* n = playerLabel(fe10_snd_sPoolD[i]);
        if (n) { snprintf(b, sizeof b, "D%d=%s ", i, n); o += b; }
    }
    for (int c = 0; c < 8; c++) {
        float* fa = soundBgmRampGet((signed char)c);
        float* fb = soundEnvRampGet((signed char)c);
        snprintf(b, sizeof b, "c%d=%.2f/%.2f ", c, fa[4], fb[4]);
        o += b;
    }
    return o;
}
void musicTrace() {
    static const bool tr = getenv("FE10_TRACE_MUSIC") != nullptr;
    if (!tr) return;
    static std::string last;
    static unsigned frame;
    frame++;
    std::string now = musicState();
    if (now != last) fprintf(stderr, "fe10-music: f%u %s\n", frame, now.c_str());
    last.swap(now);
}

/* Music. Pool A holds the music players: slot 0 the map theme, slot 1 phase jingles, death
   themes (chapterVictoryConditionGet: BGM_DEAD1 for a lord, which keeps looping into the Game Over, BGM_DEAD2
   for others) and event themes, slot 3 the battle theme (kept paused until the phase ends).
   Slot 0 needs nothing: the map's music keeper (rT mapMusicStep, every frame) plays the theme
   the chapter table gives for the restored state (rO soundMapBgmLookup, chapter conditions + phase)
   and pauses it while the chapter's event theme (soundMapBgmSlotFind) plays. The other slots are not
   in the state stream, so a rewind left a death theme or an event theme running over the
   restored step. The snapshot keeps which labels were playing; the restore stops what the
   step did not have, starts the chapter's event theme again if the step had it, and resets
   the channel 6 duck the death sequence uses. */
const char* playingLabel(int slot) {
    const char* n = playerLabel(fe10_snd_sPoolA[slot]);
    return n && soundBgmFindByName(n) == slot ? n : nullptr;
}
void captureMusic(Snap& s) {
    for (int i = 0; i < 4; i++) {
        const char* n = playingLabel(i);
        s.bgm[i] = n ? n : "";
    }
    s.duck = soundEnvRampGet(6)[4];
}
void restoreMusic(const Snap& s) {
    static const bool tr = getenv("FE10_TRACE_REWIND") || getenv("FE10_TRACE_MUSIC");
    const char* event = soundMapBgmSlotFind(gameDataCurrentChapterRecord(lbl_803CAB38), lbl_803CAB38[0x11]);
    for (int i = 1; i < 4; i++) {
        const char* n = playingLabel(i);
        if (n && s.bgm[i] != n) {
            if (tr) fprintf(stderr, "fe10-rewind: music: stop %s (slot %d)\n", n, i);
            soundBgmStopInSlot(i, 500.0f);
            n = nullptr;
        }
        if (!n && i < 3 && event && *event && s.bgm[i] == event && soundBgmFindByName(event) < 0) {
            if (tr) fprintf(stderr, "fe10-rewind: music: start %s again (slot %d)\n", event, i);
            soundBgmStartInSlot(i, event, 1000.0f);
        }
    }
    if (soundEnvRampGet(6)[4] != s.duck) soundEnvVolumeRamp(6, s.duck, 500.0f);
}

uint64_t signature(bool core) {
    uint64_t h = 1469598103934665603ULL;
    auto mix = [&](uint8_t b) { h = (h ^ b) * 1099511628211ULL; };
    mix(lbl_803CAB38[0x11]);
    mix(lbl_803CAB38[0x12]);
    mix(lbl_803CAB38[0x13]);
    if (lbl_804CB810)
        for (int i = 0; i < 0xFE; i++) {
            const uint8_t* u = lbl_804CB810 + (size_t)i * 0x3F0;
            for (int k = 0xEC; k < 0x3F0; k++) {
                if (core && k >= 0x108 && k < 0x110) mix(k == 0x10C ? (u[k] & 1) : 0);
                else mix(u[k]);
            }
        }
    return h;
}
/* the entries of the map object list (doors, chests, ruins, burnt supplies, light barriers ...), as x | y << 8 | type << 16 */
std::vector<uint32_t> openScenery() {
    std::vector<uint32_t> v;
    uint32_t list = *(const uint32_t*)lbl_803CB770;
    int n = *(const int32_t*)(lbl_803CB770 + 4);
    if (getenv("FE10_TRACE_REWIND")) {
        fprintf(stderr, "fe10-rewind: traps %#x n %d:", list, n);
        for (int i = 0; list && i < n && i < 0x80; i++) {
            const uint8_t* q = (const uint8_t*)(fe10_win + list) + i * 8;
            fprintf(stderr, " %d,%d:%02x", (int8_t)q[0], (int8_t)q[1], q[2]);
        }
        fprintf(stderr, "\n");
    }
    if (!list || n <= 0 || n > 0x80) return v;
    const uint8_t* t = (const uint8_t*)(fe10_win + list);
    for (int i = 0; i < n; i++, t += 8)
        v.push_back(t[0] | t[1] << 8 | (uint32_t)t[2] << 16);
    return v;
}
/* what the map objects of the list look like: undo every entry that is gone, then let the game apply the
   list as after a load (rL sceneryEntriesApplyOnLoad, which also makes the models of light barriers and marks) */
void dropTrapModels() {
    uint32_t list = *(const uint32_t*)lbl_803CB770;
    int n = *(const int32_t*)(lbl_803CB770 + 4);
    for (int i = 0; list && i < n && i < 0x80; i++) mapObjEffectDismiss((uint8_t*)(fe10_win + list) + i * 8, 0);
}
void undoEntry(void* m, uint32_t k) {
    int x = (int8_t)(k & 0xFF), y = (int8_t)(k >> 8 & 0xFF), type = (int)(k >> 16);
    auto at = [&](int with, int without) { return (uint8_t*)sceneryFindEntryByFlags(m, x, y, with, without); };
    uint8_t* e = nullptr;
    switch (type) {
    case 0x21: scriptInstantDoorClose(x, y); break;
    case 0x22: scriptInstantRoofClose(x, y); break;
    case 0x23: if ((e = at(0x200, 0x410))) sceneryEntryApplyAction(e, nullptr, 3); break;
    case 0x24: if ((e = at(0x40000, 0x10))) sceneryEntryAnimClampZero(e); break;
    case 0x25:
        if ((e = at(0x800, 0x20000))) sceneryEntrySetVisible(e, 1), sceneryEntrySetAlpha(e, 0xFF);
        if ((e = at(0x20000, 0))) sceneryEntryAnimClampZero(e), sceneryEntrySetVisible(e, 0);
        break;
    case 0x26: if ((e = at(0x800, 0x10))) sceneryEntryCloseInstant(e, 0); break;
    case 0x27: if ((e = at(0x10000, 0))) sceneryEntryAnimClampZero(e), sceneryEntryCloseInstant(e, 0); break;
    case 0x28: if ((e = at(0x200, 0x10))) sceneryEntryAnimClampZero(e); break;
    case 0x29: if ((e = at(0x80000, 0x10))) sceneryEntrySetVisible(e, 1); break;
    case 6: fireSceneryStop(x, y, 0, nullptr); break;
    case 0x13: if ((e = at(0x40000000, 0x10))) sceneryEntrySetVisible(e, 0); break;
    case 0x12: {
        void* l[16];
        int n = sceneryCollectEntriesAtPoint(m, x, y, 0x1004200, 0x10, l);
        for (int i = 0; i < n && i < 16; i++) sceneryEntryAnimClampZero((uint8_t*)l[i]), sceneryEntrySetVisible(l[i], 1);
        break;
    }
    default: return;
    }
    if (getenv("FE10_TRACE_REWIND")) fprintf(stderr, "fe10-rewind: scenery %#x undone at %d,%d (%p)\n", type, x, y, (void*)e);
}
void syncScenery(const std::vector<uint32_t>& before) {
    void* m = sceneryRootGet();
    if (!m) return;
    std::vector<uint32_t> after = openScenery();
    uint8_t* list = (uint8_t*)(fe10_win + *(const uint32_t*)lbl_803CB770);
    int32_t& n = *(int32_t*)(lbl_803CB770 + 4);
    const int n0 = n;
    std::vector<uint8_t> keep(list, list + (size_t)n0 * 8);
    for (uint32_t k : before)
        if (std::find(after.begin(), after.end(), k) == after.end()) undoEntry(m, k);
    memcpy(list, keep.data(), keep.size());   /* the commands above change entries (a wall's hp) */
    n = n0;
    sceneryEntriesApplyOnLoad(m);
}
int turnNow() { return *(const int16_t*)(lbl_803CAB38 + 0x12); }

/* ---- what happened in a step (shown in the rewind window) ---- */
void captureUnits(std::vector<UInfo>& v) {
    v.assign(0xFE, UInfo{});
    if (!lbl_804CB810) return;
    for (int i = 0; i < 0xFE; i++) {
        const uint8_t* u = lbl_804CB810 + (size_t)i * 0x3F0;
        UInfo& o = v[i];
        o.person = *(const uint32_t*)(u + 0xEC);
        if (!o.person) continue;
        o.x = (int8_t)u[0x102];
        o.y = (int8_t)u[0x103];
        o.hp = (int8_t)u[0x114];
        o.acted = u[0x10C] & 1;
        o.lv = u[0xFE];
        o.exp = u[0xFF];
        uint32_t army = *(const uint32_t*)(u + 0xF4);
        o.side = army ? (int8_t) * ((const uint8_t*)(fe10_win + army) + 8) : -1;
        for (int k = 0; k < 7; k++) {
            const uint8_t* sl = u + 0x1BC + k * 0x28;
            o.item[k] = *(const uint32_t*)sl;
            uint64_t h = 1469598103934665603ULL;
            for (int b = 4; b < 0x28; b++) h = (h ^ sl[b]) * 1099511628211ULL;
            o.use[k] = o.item[k] ? h : 0;
        }
    }
}
/* the unit's name as the game shows it (person +4 = MPID string, looked up in the message files) */
std::string unitName(const UInfo& u) {
    static std::map<uint32_t, std::string> cache;
    auto it = cache.find(u.person);
    if (it != cache.end()) return it->second;
    std::string r = "A unit";
    if (u.person) {
        uint32_t mpid = *(const uint32_t*)(fe10_win + u.person + 4);
        if (mpid) {
            const char* t = messageTextResolve((const char*)(fe10_win + mpid));
            if (t && *t) {
                std::string g;
                for (const unsigned char* c = (const unsigned char*)t; *c >= 0x20 && g.size() < 40; c++) {
                    if (*c < 0x7F) g += (char)*c;   /* the game's text is Windows-1252, ours is UTF-8 */
                    else if (*c >= 0xA0) g += (char)(0xC0 | *c >> 6), g += (char)(0x80 | (*c & 0x3F));
                    else g += '?';
                }
                if (!g.empty()) r = g;
            }
        }
    }
    cache[u.person] = r;
    return r;
}
int itemCount(const UInfo& u) {
    int n = 0;
    for (int k = 0; k < 7; k++) n += u.item[k] != 0;
    return n;
}
bool itemsDiffer(const UInfo& a, const UInfo& b) {
    for (int k = 0; k < 7; k++)
        if (a.item[k] != b.item[k] || a.use[k] != b.use[k]) return true;
    return false;
}
/* the map object list, one entry (8 bytes, little-endian: x, y, type, +3..+7 data) per number */
std::vector<uint64_t> captureObjects() {
    std::vector<uint64_t> v;
    const uint32_t list = *(const uint32_t*)lbl_803CB770;
    const int n = *(const int32_t*)(lbl_803CB770 + 4);
    if (!list || n <= 0 || n > 0x80) return v;
    v.resize((size_t)n);
    memcpy(v.data(), (const uint8_t*)(fe10_win + list), v.size() * 8);
    return v;
}
/* what a unit did to a map object; "" = nothing known */
std::string objectAction(const std::vector<uint64_t>& before, const std::vector<uint64_t>& after) {
    auto find = [](const std::vector<uint64_t>& v, uint64_t e) -> const uint64_t* {   /* same tile and type */
        for (const uint64_t& o : v)
            if ((o & 0xFFFFFF) == (e & 0xFFFFFF)) return &o;
        return nullptr;
    };
    auto type = [](uint64_t e) { return (int)(e >> 16 & 0xFF); };
    auto hp = [](uint64_t e) { return (int)(e >> 32 & 0xFF); };
    for (uint64_t e : before) {
        const uint64_t* now = find(after, e);
        /* 4 = the hp of a breakable tile: gone when a blow destroys it (rT battleResultsWriteBack), 0 when it is opened */
        if (type(e) == 4 && !now) return " broke a door or wall";
        if (type(e) == 4 && hp(*now) && hp(*now) < hp(e)) return " attacked a door or wall";
        if (type(e) == 7 && now && (*now >> 40 & 0xFF) < (e >> 40 & 0xFF)) return " attacked";   /* ballista: +5 = shots left */
        if (type(e) == 6 && !now) return " put out a fire";
    }
    for (uint64_t e : after)
        if (!find(before, e)) switch (type(e)) {
            case 6: return " set a fire";
            case 0x21: return " opened a door";
            case 0x23: return " opened a chest";
            case 0x26: case 0x27: return " used a map object";
            }
    return "";
}
/* the same things in another order: a weapon was equipped */
bool onlyReordered(const UInfo& a, const UInfo& b) {
    std::vector<std::pair<uint32_t, uint64_t>> x, y;
    for (int k = 0; k < 7; k++) x.push_back({a.item[k], 0}), y.push_back({b.item[k], 0});
    std::sort(x.begin(), x.end());
    std::sort(y.begin(), y.end());
    return x == y;
}
std::string describe(const std::vector<UInfo>& pv, const std::vector<UInfo>& nv, const std::vector<uint64_t>& po, const std::vector<uint64_t>& no,
                     int* actorOut = nullptr) {
    int actor = -1;
    auto live = [&](int i) { return pv[i].person && nv[i].person; };
    for (int i = 0; i < 0xFE && actor < 0; i++)
        if (live(i) && !pv[i].acted && nv[i].acted && nv[i].side == 0) actor = i;
    for (int i = 0; i < 0xFE && actor < 0; i++)
        if (live(i) && !pv[i].acted && nv[i].acted) actor = i;
    for (int i = 0; i < 0xFE && actor < 0; i++)
        if (live(i) && (pv[i].x != nv[i].x || pv[i].y != nv[i].y)) actor = i;
    for (int i = 0; i < 0xFE && actor < 0; i++)
        if (live(i) && itemsDiffer(pv[i], nv[i])) actor = i;
    if (actorOut) *actorOut = actor;
    if (actor < 0) return "Something changed";
    std::string who = unitName(nv[actor]);
    const UInfo &p = pv[actor], &n = nv[actor];
    int hit = -1, killed = 0, hits = 0, healed = -1, tradeWith = -1;
    for (int i = 0; i < 0xFE; i++) {
        if (i == actor || !pv[i].person) continue;
        bool dead = !nv[i].person || nv[i].hp <= 0;
        if (dead && pv[i].hp > 0) hits++, hit = i, killed = 1;
        else if (!dead && nv[i].hp < pv[i].hp) hits++, hit = i, killed = 0;
        else if (!dead && nv[i].hp > pv[i].hp && healed < 0) healed = i;
        if (!dead && itemsDiffer(pv[i], nv[i]) && tradeWith < 0) tradeWith = i;
    }
    bool moved = p.x != n.x || p.y != n.y;
    bool itemsChanged = itemsDiffer(p, n);
    bool expChanged = p.lv != n.lv || p.exp != n.exp;
    if (hits > 0) {
        if (hits == 1) return who + (killed ? " defeated " : " attacked ") + unitName(pv[hit]);
        return who + " attacked";
    }
    if (std::string o = objectAction(po, no); !o.empty()) return who + o;
    for (int i = 0; i < 0xFE; i++)
        if (i != actor && live(i) && pv[i].side > 0 && nv[i].side == 0) return who + " recruited " + unitName(nv[i]);
    if (healed >= 0 && (itemsChanged || n.hp < p.hp)) return who + " healed " + unitName(nv[healed]);   /* Sacrifice costs own hp */
    if (n.hp < p.hp) return who + " attacked";   /* the target dodged and hit back */
    if (tradeWith >= 0 && itemsChanged) return who + " traded with " + unitName(nv[tradeWith]);
    if (itemsChanged) {
        if (n.hp > p.hp) return who + " used an item";
        if (!n.acted && !expChanged && onlyReordered(p, n)) return who + " changed equipment";
        if (itemCount(n) > itemCount(p)) return who + " picked up an item";
        return who + (expChanged ? " attacked" : " used an item");
    }
    if (moved) return who + " moved";
    return who + " waited";
}

/* fe10_rewind_add_state (rewind.h): host state kept with every snapshot */
struct ExtraState {
    void (*save)(Fe10RewindPut put, void* ctx);
    void (*restore)(const void* data, unsigned long size);
};
ExtraState gExtra[8];   /* constant-initialized: registrations may come from static constructors */
int gExtraCount;
void putExtra(void* ctx, const void* data, unsigned long size) {
    auto* v = static_cast<std::vector<uint8_t>*>(ctx);
    v->insert(v->end(), static_cast<const uint8_t*>(data), static_cast<const uint8_t*>(data) + size);
}

/* ---- the newest action (checkpoints.cpp names its files after it), kept with rewind off too ---- */
std::vector<UInfo> gActUnits;
std::vector<uint64_t> gActObjs;
uint64_t gActCore;
int gActTurn;
std::string gAct;   /* "Edward attacked Bandit"; "start" = nothing done in this turn yet; "" = not known */
void noteAction() {
    uint64_t core = signature(true);
    if (!gActUnits.empty() && core == gActCore) return;
    std::vector<UInfo> now;
    captureUnits(now);
    std::vector<uint64_t> objs = captureObjects();
    if (gActUnits.empty()) {   /* the map has just begun, or a battle save of any moment was resumed: "" */
        gAct = "start";
        for (const UInfo& u : now)
            if (u.person && u.side == 0 && u.acted) gAct.clear();
    } else {
        gAct = gActTurn != turnNow() ? "start" : describe(gActUnits, now, gActObjs, objs);
    }
    gActUnits.swap(now);
    gActObjs.swap(objs);
    gActCore = core;
    gActTurn = turnNow();
}

const char kResumed[] = "Battle resumed";   /* first step of a map entered in the middle of a turn, last action not known */

bool captureSnap(Snap& s, uint64_t sig, uint64_t core) {
    s.data.assign(kStreamSize, 0xFF);
    static uint8_t hdr[kHeaderSize];
    memcpy(hdr, lbl_80429400, kHeaderSize);   /* the writer stamps header fields; keep them */
    MemStream w{};
    w.vtbl = lbl_80380928;
    w.base = w.cur = s.data.data();
    w.size = (uint32_t)kStreamSize;
    gameSnapshotWrite(&w);
    memcpy(lbl_80429400, hdr, kHeaderSize);
    size_t used = (size_t)(w.cur - w.base);
    if (used == 0 || used > kStreamSize) {
        fprintf(stderr, "fe10-rewind: snapshot failed (%zu bytes)\n", used);
        return false;
    }
    s.data.resize(used + 0x40);
    memcpy(s.rng, lbl_804CB5D0, sizeof s.rng);
    for (int k = 0; k < 6; k++) s.sort[k] = *kSortState[k];
    memcpy(s.flagNames, lbl_803CAB38 + kFlagNames, kFlagNamesSize);
    s.sig = sig;
    s.core = core;
    s.turn = turnNow();
    captureUnits(s.units);
    s.objs = captureObjects();
    captureMusic(s);
    s.extra.resize((size_t)gExtraCount);
    for (int k = 0; k < gExtraCount; k++) gExtra[k].save(putExtra, &s.extra[k]);
    return true;
}
void takeSnapshot(uint64_t sig, uint64_t core) {
    Snap s;
    if (!captureSnap(s, sig, core)) return;
    if (!gRing.empty() && gRing.back().core == core && gRing.back().turn == s.turn) {
        /* same step, only flag bits moved on: keep the label, take the newer state */
        Snap& top = gRing.back();
        top.data.swap(s.data);
        memcpy(top.rng, s.rng, sizeof s.rng);
        memcpy(top.sort, s.sort, sizeof s.sort);
        memcpy(top.flagNames, s.flagNames, kFlagNamesSize);
        top.sig = sig;
        top.units = std::move(s.units);
        top.objs = std::move(s.objs);
        for (int k = 0; k < 4; k++) top.bgm[k] = s.bgm[k];
        top.duck = s.duck;
        top.extra.swap(s.extra);
        if (getenv("FE10_TRACE_REWIND")) fprintf(stderr, "fe10-rewind: refreshed %zu \"%s\"\n", gRing.size() - 1, top.label.c_str());
        return;
    }
    s.action = (!gRing.empty() && gRing.back().turn == s.turn) ? gRing.back().action + 1 : 0;
    if (gRing.empty() && gAct != "start") {   /* a loaded checkpoint or battle save (noteAction ran just before) */
        s.action = 1;
        s.what = gAct.empty() ? kResumed : gAct;
    } else if (gRing.empty()) s.what = s.turn <= 1 ? "Chapter start" : "Start of the turn";
    else if (gRing.back().turn != s.turn) s.what = gLast.empty() ? "Turn ended" : gLast, s.actor = gLastActor;
    else s.what = describe(gRing.back().units, s.units, gRing.back().objs, s.objs, &s.actor);
    gLast.clear(), gLastActor = -1;
    char b[160];
    snprintf(b, sizeof b, "Turn %d · %s", s.turn, s.what.c_str());
    s.label = b;
    if (gRing.size() >= kMaxSnaps) gRing.erase(gRing.begin());
    gRing.push_back(std::move(s));
    static const bool trace = getenv("FE10_TRACE_REWIND") != nullptr;
    if (trace && lbl_804CB810) {   /* which unit bytes changed since the previous snapshot */
        static std::vector<uint8_t> prev;
        std::vector<uint8_t> now(lbl_804CB810, lbl_804CB810 + 0xFE * 0x3F0);
        if (prev.size() == now.size()) {
            int shown = 0;
            for (int i = 0; i < 0xFE && shown < 12; i++)
                for (int k = 0xEC; k < 0x3F0 && shown < 12; k++)
                    if (now[i * 0x3F0 + k] != prev[i * 0x3F0 + k]) {
                        fprintf(stderr, "fe10-rewind:   unit %d +%#x %02x -> %02x\n", i + 1, k, prev[i * 0x3F0 + k], now[i * 0x3F0 + k]);
                        shown++;
                    }
        }
        prev.swap(now);
    }
    if (trace)
        fprintf(stderr, "fe10-rewind: snapshot %zu \"%s\" %zu bytes rng %04x %04x %04x\n", gRing.size() - 1,
                gRing.back().label.c_str(), gRing.back().data.size() - 0x40, lbl_804CB5D0[0], lbl_804CB5D0[1], lbl_804CB5D0[2]);
}
/* own phase, a unit has just acted: name it now, the phase may end with it */
void watchLastAction() {
    if (gRing.empty() || lbl_803CAB38[0x11] != 0 || gRing.back().turn != turnNow() || !lbl_804CB810 || lbl_804CB618) return;
    const std::vector<UInfo>& was = gRing.back().units;
    int slot = -1;
    for (int i = 0; i < 0xFE; i++) {
        const uint8_t* u = lbl_804CB810 + (size_t)i * 0x3F0;
        if (!*(const uint32_t*)(u + 0xEC) || !(u[0x10C] & 1) || was[i].acted || was[i].side != 0) continue;
        if (slot >= 0) return;   /* more than one: the turn was ended by hand */
        slot = i;
    }
    if (slot < 0 || (slot == gLastActor && !gLast.empty())) return;
    std::vector<UInfo> now;
    captureUnits(now);
    gLast = describe(was, now, gRing.back().objs, captureObjects(), &gLastActor);
    gLastActor = slot;
}
} // namespace

extern "C" {
int fe10_ironman_active(void);   /* ironman.cpp */
int fe10_rewind_enabled(void) { return fe10_setting_bool("rewind.enabled", 0) && !fe10_ironman_active(); }
int fe10_rewind_limit(void) {
    int n = fe10_setting_int("rewind.per_chapter", 3);
    return n < 0 ? 0 : n;
}
int fe10_rewind_same_rng(void) { return strcmp(fe10_setting("rewind.rng", "same"), "new") != 0; }   /* default keep (2026-12-20) */

void fe10_rewind_map_start(int resume) {
    gResumed = true;
    mapStart(resume != 0);
}
}  // extern "C"
namespace {
void mapStart(bool resume) {
    gRing.clear();
    gLast.clear(), gLastActor = -1;
    gViewing = false;
    gAccepted = false;
    gGameOver = false;   /* a caught Game Over belongs to the map before (a save or checkpoint was loaded) */
    gStable = 0;
    gRestored = false;
    gActUnits.clear();
    gAct.clear();
    if (getenv("FE10_TRACE_REWIND"))
        fprintf(stderr, "fe10-rewind: map start (%s), playthrough %016llx chapter %d\n", resume ? "resumed" : "fresh",
                (unsigned long long)chapterKey().first, chapterKey().second);
    if (resume) return;
    std::lock_guard lk{gUsesMu};
    loadUses();
    auto it = gUses.find(chapterKey());
    if (it != gUses.end() && it->second) {
        it->second = 0;
        saveUses();
    }
}
}  // namespace
extern "C" {

void fe10_rewind_frame(void) {
    musicTrace();
    bool map = procFind(kBMapMain) != nullptr;
    if (!map) {
        if (gMap) gRing.clear();
        gViewing = false;
        if (gGameOver) fprintf(stderr, "fe10-rewind: the map ended before the rewind of a Game Over\n");
        gGameOver = false;
        gMap = false;
        gReady = false;
        return;
    }
    if (!gMap) {   /* a battle map appeared: fresh unless mapMainResumeFromSuspend just resumed a suspend */
        if (!gResumed) mapStart(false);
        gResumed = false;
    }
    gMap = true;
    gReady = freeCursor();
    if (gViewing) {   /* the map shows another moment: nothing here is a step */
        gStable = 0;
        if (!gReady) fe10_rewind_view_cancel();   /* something else took the map (a script) */
        return;
    }
    if (!gReady && fe10_rewind_enabled()) watchLastAction();
    if (gGameOver) {   /* the lord fell: wait until the free cursor is back, then go to the newest step */
        if (gReady) gGameOverWait++;
        if (!gReady || gRing.empty()) {
            gStable = 0;
            return;
        }
        uint64_t sg = signature(false);
        if (sg != gLastSig) {
            gLastSig = sg;
            gStable = 0;
            return;
        }
        if (++gStable < kStableFrames) return;
        if (gAsk && gAsk()) return;   /* the player chooses */
        gGameOver = false;
        std::string label = gRing.back().label;
        if (restoreTo((int)gRing.size() - 1, true)) {
            std::string m = "Game Over averted: rewound to \"" + label + "\"";
            notify(m.c_str());
        } else {
            notify("Game Over: rewind failed", 1);
        }
        return;
    }
    if (!gReady || (!fe10_rewind_enabled() && !fe10_checkpoints_enabled())) {
        gStable = 0;
        return;
    }
    uint64_t sig = signature(false);
    if (sig != gLastSig) {
        static const char* tr = getenv("FE10_TRACE_REWIND");
        if (tr && atoi(tr) >= 2 && lbl_804CB810) {   /* which unit bytes keep the state from settling */
            static std::vector<uint8_t> prev;
            static int lines;
            size_t n = (size_t)0xFE * 0x3F0;
            if (prev.size() == n && lines < 400)
                for (size_t k = 0; k < n; k++)
                    if (k % 0x3F0 >= 0xEC && prev[k] != lbl_804CB810[k] && lines++ < 400)
                        fprintf(stderr, "fe10-rewind: unit %zu +0x%zx %02x -> %02x\n", k / 0x3F0 + 1, k % 0x3F0, prev[k], lbl_804CB810[k]);
            prev.assign(lbl_804CB810, lbl_804CB810 + n);
        }
        gLastSig = sig;
        gStable = 0;
        return;
    }
    if (++gStable < kStableFrames) return;
    if (gStable == kStableFrames) noteAction();
    if (!fe10_rewind_enabled()) return;
    if (gRestored && !gRing.empty()) {
        gRing.back().sig = sig;
        gRing.back().core = signature(true);
        gRestored = false;
    }
    if (gRing.empty() || gRing.back().sig != sig) takeSnapshot(sig, signature(true));
}

const char* fe10_last_action(void) {
    if (fe10_map_free_cursor()) noteAction();
    return gAct.c_str();
}
/* the units have just been replaced: what happened before them is WHAT */
void fe10_last_action_set(const char* what) {
    captureUnits(gActUnits);
    gActObjs = captureObjects();
    gActCore = signature(true);
    gActTurn = turnNow();
    gAct = what;
}
int fe10_map_free_cursor(void) { return gMap && gReady && !gGameOver && !gViewing; }
int fe10_rewind_ready(void) { return gReady && gStable >= kStableFrames && !gRestored && !gRing.empty() && gRing.back().sig == gLastSig; }
int fe10_rewind_count(void) { return (int)gRing.size(); }
const char* fe10_rewind_what(int i) { return i >= 0 && i < (int)gRing.size() ? gRing[i].what.c_str() : gEmpty.c_str(); }
const char* fe10_rewind_label(int i) { return i >= 0 && i < (int)gRing.size() ? gRing[i].label.c_str() : gEmpty.c_str(); }
int fe10_rewind_turn(int i) { return i >= 0 && i < (int)gRing.size() ? gRing[i].turn : 0; }
int fe10_rewind_uses(void) {
    std::lock_guard lk{gUsesMu};
    loadUses();
    auto it = gUses.find(chapterKey());
    return it == gUses.end() ? 0 : it->second;
}

int fe10_rewind_restore(int i) { return restoreTo(i, false); }
}  // extern "C"
namespace {
/* put the units, the map and the game data of S on the running map; cursor and camera go to the tile (cx, cy).
   The random numbers, the mods' state and the music are the caller's (a view leaves them alone) */
void checkApplied(const Snap& s, double ms);
void applySnap(Snap& s, float cx, float cy, bool snapCamera) {
    const auto t0 = std::chrono::steady_clock::now();
    static uint8_t hdr[kHeaderSize];
    memcpy(hdr, lbl_80429400, kHeaderSize);   /* save-slot metadata and the options stay as they are now */
    uint8_t* cam = (uint8_t*)cameraGetActive();
    uint8_t camera[0x68];   /* the stream also has the zoom of that moment: the player's present one stays */
    if (cam) memcpy(camera, cam + 4, sizeof camera);
    uint16_t rng[3];
    memcpy(rng, lbl_804CB5D0, sizeof rng);
    /* No gameDataFlagArraysClear here (the tutorial demo's restore trims the named flags its demo map
       added): on the running chapter that would drop every flag name the chapter script
       registered, and events conditioned on one (Talk: Laura -> Aran in 1-3, villages) stop
       being offered. The names of the snapshot go back instead; the bits come from the stream. */
    unitsStopModelsAllArmies();
    std::vector<uint32_t> scenery = openScenery();
    dropTrapModels();
    MemStream r{};
    streamInitRead(&r, s.data.data());
    gameSnapshotRead(&r);
    r.vtbl = lbl_80380940;
    memcpy(lbl_803CAB38 + kFlagNames, s.flagNames, kFlagNamesSize);
    memcpy(lbl_80429400, hdr, kHeaderSize);
    if (cam) memcpy(cam + 4, camera, sizeof camera);
    syncScenery(scenery);
    optionsApplyAll(gameDataSettingsPtr(lbl_803CAB38));
    mapUnitsAndFogRefresh(lbl_803EC898);
    unitsStartModelsActiveArmies();
    unitsRefreshMapPositionsActiveArmies();
    for (int k = 0; k < 6; k++) *kSortState[k] = s.sort[k];
    memcpy(lbl_804CB5D0, rng, sizeof rng);
    mapCursorSetTilePos(lbl_803CAB38, floorf(cx), floorf(cy));   /* takes the tile, adds 0.5 itself */
    if (snapCamera) cameraSnapFocusAndEye();
    if (getenv("FE10_TRACE_REWIND")) checkApplied(s, std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count());
}
/* FE10_TRACE_REWIND: written again, the state has to give the bytes it came from (but for the cursor,
   the camera and the time stamps) */
void checkApplied(const Snap& s, double ms) {
    Snap now;
    if (!captureSnap(now, 0, 0)) return;
    size_t n = 0;
    std::string at;
    for (size_t k = 0; k < std::min(now.data.size(), s.data.size()); k++)
        if (now.data[k] != s.data[k] && ++n <= 12) at += " " + std::to_string(k);
    fprintf(stderr, "fe10-rewind: applied \"%s\" in %.1f ms, %zu of %zu bytes differ:%s\n", s.label.c_str(), ms, n, s.data.size(), at.c_str());
}
void cursorTile(float& x, float& y) {
    memcpy(&x, lbl_803CAB38 + 0x934, 4);
    memcpy(&y, lbl_803CAB38 + 0x938, 4);
}
/* the state on the map was replaced: the next look at the free cursor adopts it */
void settleAgain() {
    gLastSig = 0;
    gStable = 0;
    gRestored = true;
    gLast.clear(), gLastActor = -1;
}
int usesLeft() {
    int limit = fe10_rewind_limit();
    return limit ? std::max(0, limit - fe10_rewind_uses()) : 1 << 30;
}
/* the map shows snapshot i already: make it the present */
void commitTo(int i) {
    Snap& s = gRing[i];
    if (fe10_rewind_same_rng()) memcpy(lbl_804CB5D0, s.rng, sizeof s.rng);
    for (int k = 0; k < gExtraCount && k < (int)s.extra.size(); k++) gExtra[k].restore(s.extra[k].data(), s.extra[k].size());
    restoreMusic(s);
    fprintf(stderr, "fe10-rewind: back to \"%s\" (%d of %d), rng %s\n", s.label.c_str(), i, (int)gRing.size() - 1,
            fe10_rewind_same_rng() ? "as then" : "new");
    gRing.resize((size_t)i + 1);
    settleAgain();
    fe10_last_action_set(!s.action ? "start" : s.what == kResumed ? "" : s.what.c_str());
    std::lock_guard lk{gUsesMu};
    loadUses();
    gUses[chapterKey()]++;
    saveUses();
}
/* force: Game Over recovery, the target may be the newest snapshot and the current state need not
   match it (the lord died after it) */
int restoreTo(int i, bool force) {
    if (i < 0 || (!force && i + 1 >= (int)gRing.size()) || i >= (int)gRing.size()) return 0;
    if (gViewing || (!force && !fe10_rewind_ready()) || usesLeft() <= 0) return 0;
    float cx, cy;
    cursorTile(cx, cy);
    applySnap(gRing[i], cx, cy, true);
    commitTo(i);
    return 1;
}
/* the step from point p to the next one: the name and the slot of its unit */
const std::string& stepAfter(int p, int& actor) {
    static const std::string kEnd = "Turn ended", kLost = "The last action";
    if (p + 1 < (int)gRing.size()) return actor = gRing[p + 1].actor, gRing[p + 1].what;
    actor = gLastActor;
    if (!gLast.empty()) return gLast;
    return gViewOver && gPresent.turn == gRing[p].turn ? kLost : kEnd;
}
}  // namespace
extern "C" {
int fe10_rewind_gameover(void) {
    if (!fe10_rewind_enabled() || !fe10_setting_bool("rewind.gameover", 1)) return 0;
    if (gAccepted || gRing.empty() || !gMap || usesLeft() <= 0) return 0;
    if (!gGameOver) {
        gGameOver = true;
        gGameOverWait = 0;
        fprintf(stderr, "fe10-rewind: Game Over caught, rewinding to \"%s\" at the next free cursor\n", gRing.back().label.c_str());
    }
    return 1;
}
int fe10_rewind_pending(void) { return gGameOver; }

/* ---- the window's points: every snapshot, then the present (rewind.h) ---- */
int fe10_rewind_viewing(void) { return gViewing; }
int fe10_rewind_view_begin(void) {
    if (gViewing || !gReady || gRing.empty()) return 0;
    if (!gGameOver && (!fe10_rewind_ready() || gRing.size() < 2)) return 0;
    gPresent = Snap{};
    if (!captureSnap(gPresent, 0, 0)) return 0;
    gPresent.turn = turnNow();
    cursorTile(gHomeX, gHomeY);
    gViewOver = gGameOver;
    gViewing = true;
    gShown = fe10_rewind_points() - 1;
    return 1;
}
/* without a Game Over the newest snapshot is the present */
int fe10_rewind_points(void) { return (int)gRing.size() + (gViewing && gViewOver ? 1 : 0); }
int fe10_rewind_view_gameover(void) { return gViewing && gViewOver; }
const char* fe10_rewind_point_step(int p) {
    if (p < 0 || p >= fe10_rewind_points()) return gEmpty.c_str();
    if (p == fe10_rewind_points() - 1) return gViewing && gViewOver ? "Game Over" : "Now";
    int actor;
    return stepAfter(p, actor).c_str();
}
int fe10_rewind_point_turn(int p) {
    if (gViewing && gViewOver && p == (int)gRing.size()) return gPresent.turn;
    return fe10_rewind_turn(p);
}
void fe10_rewind_view(int p) {
    if (!gViewing || p == gShown || p < 0 || p >= fe10_rewind_points()) return;
    const bool present = p == fe10_rewind_points() - 1;
    Snap& s = present ? gPresent : gRing[p];
    float x = gHomeX, y = gHomeY;
    int actor = -1;
    if (!present) stepAfter(p, actor);
    if (actor >= 0 && actor < (int)s.units.size() && s.units[actor].person && s.units[actor].x >= 0 && s.units[actor].y >= 0)
        x = s.units[actor].x, y = s.units[actor].y;   /* who acts next stands under the cursor */
    applySnap(s, x, y, false);
    gShown = p;
}
/* leave the window: the present is back */
void fe10_rewind_view_cancel(void) {
    if (!gViewing) return;
    const std::string act = gAct;
    const std::string last = gLast;
    const int lastActor = gLastActor;
    const bool moved = gShown != fe10_rewind_points() - 1;
    if (moved) applySnap(gPresent, gHomeX, gHomeY, false);
    gViewing = false;
    if (!moved) return;
    settleAgain();
    gRestored = !gViewOver;   /* after a Game Over the newest snapshot is not what the map shows */
    gLast = last, gLastActor = lastActor;
    fe10_last_action_set(act.c_str());
}
/* the shown point becomes the present: 1 = rewound (one use), 0 = refused, still open */
int fe10_rewind_view_commit(void) {
    if (!gViewing || gShown >= (int)gRing.size() || (!gViewOver && gShown == (int)gRing.size() - 1) || usesLeft() <= 0) return 0;
    gViewing = false;
    gGameOver = false;
    commitTo(gShown);
    return 1;
}
/* the Game Over the window was opened for happens after all */
void fe10_rewind_accept_gameover(void) {
    if (!gViewing || !gViewOver) return;
    fe10_rewind_view_cancel();
    gGameOver = false;
    gAccepted = true;
    fprintf(stderr, "fe10-rewind: the Game Over is accepted\n");
    scriptSet("gf_gameover");
    gameEndFlagsDispatch();
}
void fe10_rewind_set_ask(int (*fn)(void)) { gAsk = fn; }
int fe10_rewind_holds_cursor(void) { return gGameOver && gGameOverWait < 600; }   /* the limit: never lock the player out */
void fe10_rewind_trace_call(int flagSet, int idx) {   /* FE10_TRACE_REWIND: is the Game Over check reached? */
    static const bool tr = getenv("FE10_TRACE_REWIND") != nullptr;
    static int calls;
    if (tr && (calls++ % 50 == 0 || flagSet)) fprintf(stderr, "fe10-rewind: Game Over check call %d, flag %d (table slot %d)\n", calls, flagSet, idx);
}
void fe10_rewind_set_notify(void (*fn)(const char*, int)) { gNotify = fn; }
int fe10_rewind_add_state(void (*save)(Fe10RewindPut, void*), void (*restore)(const void*, unsigned long)) {
    if (!save || !restore || gExtraCount >= 8) return 0;
    for (int k = 0; k < gExtraCount; k++)
        if (gExtra[k].save == save && gExtra[k].restore == restore) return 1;
    gExtra[gExtraCount++] = {save, restore};
    return 1;
}
}
