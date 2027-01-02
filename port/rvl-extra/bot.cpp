/* Closed-loop test driver (FE10_BOT=script): reads the map cursor, the phase and the unit table
   from game memory every frame and presses Wii Remote buttons (channel 0, ORed in by
   fe10_KPADRead) until each script step is reached. Unlike FE10_AUTOPRESS (fixed frames) it
   does not depend on the run being frame-exact.

   Script: one command per line, '#' comments.
     wait N                 idle N frames
     waitframe N            wait for absolute bot frame N, or proceed if it has passed
     press MASK [HOLD] [AFTER]   hold MASK for HOLD reads (default 4), then idle AFTER frames (30)
     key NAME               hold a key, mouse or controller button for 6 frames ("F5", "Return", "south"), like a
                            real one: also in the mod menu, the rewind and the checkpoint window
     cursor X Y             move the map cursor to tile X,Y (d-pad; when it does not move, OK to
                            dismiss a dialog, up to 20 times)
     unit I                 move the cursor onto unit I (index into the unit table, 1-based)
     foe U                  as near, for the alive enemy of unit U that is nearest to U
     near I                 move the cursor onto the free orthogonal neighbour of unit I that is
                            closest to the cursor
     side S [TIMEOUT]       wait until phase side S (0 player, 1 enemy, ...) has lasted 90 frames
     settle [FRAMES] [TIMEOUT]  wait until the unit records (+0xEC..) and the phase have not changed
                            for FRAMES frames (300): phase-start heals end ~200 frames in; use
                            before statedump
     gone I [TIMEOUT]       wait until unit I is dead or removed
     heal ARMY              test shortcut: restore that army's units to the most hp seen on them
     weaken ARMY HP         test shortcut: cap the hp of every unit of that army (game logic and battles still run)
     guard 1|0              test shortcut, outside the player phase only: max hp of the player and allied
                            units at their class maximum, hp refilled once (see guardFrame)
     keep U                 test shortcut, outside the player phase only: unit U gets its hp back after every loss
                            (a leader whose death ends the chapter; one battle can still kill it)
     need U [PERIOD]        OK every PERIOD frames until unit U is on the map in the player phase
     untilmenu MASK PERIOD [N] WORD  press MASK every PERIOD frames until the Nth menu with entry WORD opens
     until S MASK [PERIOD]  press MASK every PERIOD frames (120) while the phase side is not S;
                            done when side S lasted 120 frames
     nextturn [TIMEOUT]     wait for the next player phase (turn counter +0x12), OK during other phases
     endblock               end of a step group: when unit/near/foe fails, the script continues here
     act U [RMIN] [RMAX] [AVOID] [MINHP] [HOLD]  select unit U (never targeting unit AVOID; skipped below MINHP hp; HOLD 1: only attack what is reachable now, never approach; above 1: the same, only enemy HOLD; -E: approach and attack enemy E only); attack the nearest alive enemy from a tile at weapon
                            range RMIN..RMAX (1..1), else move toward it and Wait
     army [SKIP] [HOLD]     act 1 2 (HOLD: act's) for every player unit on the map that has not acted, except unit SKIP (0: the first one),
                            so that the phase does not end by itself. Each action is logged as "did U X Y DOWNS TARGET rng" (the random state before it), which
                            tools/port/oracle/dolphin_win.py replays in Dolphin (command act, docs/port/ORACLE.md)
     sethp U HP             set unit U's current hp (test setups)
     setexp U EXP           set unit U's exp (test setups: level-ups)
     poke U OFF VAL         set byte OFF of unit U's record (test setups, e.g. stats at +0x119)
     peek U OFF LEN         print LEN bytes of unit U's record
     pokemap OFF VAL        set byte OFF of the map object (lbl_804CB860; rendering tests, e.g. 0x57 = strength of
                            the reflection in water). Dolphin: writep 804CB860 OFF HEX
     toward X Y [SKIP]      with a unit selected: cursor onto the reachable free tile closest to X,Y
                            by walking cost (never terrain id SKIP); OK yourself
     ready [TIMEOUT]        wait for map control: nudge the d-pad until the cursor moves, else OK
     bgm LABEL              play LABEL as the map music (pool A slot 0; tests of the rewind's music restore)
     tutno 1|0              answer every Yes/No prompt with No (tutorial offers in 1-1)
     rnglow 1|2|0           the game's random rolls all return 0 (every hit/crit/skill chance succeeds); 2: the highest value (only what
                            is certain happens)
     weatherfade A B MS     fade weather opacity from A to B (0 through 255) in milliseconds
     weather KIND           apply an in-game weather preset (0 through 21) on a loaded map
     blinkpin 1|0           portraits blink without drawing random numbers, so a conversation does not move the RNG
                            (Dolphin: write 38600003 to 800C6518; docs/port/ORACLE.md)
     phase S [TIMEOUT]      end the player phase (map menu End) and wait for the start of phase side S
     stirset N              seed randStir, the separate stream used for weather and effects
     stirlog                report that stream without consuming a draw
     rngset A B C           set the game's RNG state (3 x u16; seeded from the clock at boot, so two
                            runs only play the same battles after this, docs/port/ORACLE.md)
     dump                   print the units (index, side, x, y, hp, flags)
     drawn 1|0              print "drawn U X Y of TX TY" each time the picture of unit U passes to another tile while the
                            unit itself is on TX,TY: a walk goes over the tiles between, a unit that is only put there does not
     rewind STEPS [TIMEOUT] wait for the free map cursor, then rewind STEPS snapshots (rewind.cpp)
     rewindinfo             print the rewind snapshots and uses
     rewindopen             press the rewind button (overlay, rewind_ui.cpp)
     restart POINT [TIMEOUT]  wait for the free map cursor, then restart the chapter (0 preparations, 1 base,
                            2 chapter start; restart.cpp)
     cpsave [TIMEOUT]       save a checkpoint at the next free map cursor (checkpoints.cpp)
     cpload N [TIMEOUT]     load the N-th checkpoint (0 = newest) as soon as that is possible
     cpwait [TIMEOUT]       wait until the loaded checkpoint is on the map
     procs LABEL            print the process trees and heaps (leave.cpp)
     waitproc SCRIPT [MASK] [TIMEOUT]  wait until a process of this script address runs, pressing MASK every 60 frames
     restartinfo            print which restart points this chapter has
     door|instdoor|chest X Y  open a door (animated / instant) or a chest at X,Y (scenery tests)
     statedump PATH [LABEL] write the game memory for the state oracle (statedump.cpp,
                            docs/port/ORACLE.md)
     vtest PREFIX SEEDS     gameplay differential test calls (verify.cpp, docs/port/GAMEPLAY_VERIFY.md)
     tabledump PATH         FE10Data runtime tables (verify_tables.cpp)
     shot                   screenshot this frame (FE10_SHOT_DIR)
     shotrange N            capture the next N frames including interpolation phases
     lineup U FILE          battle-model review: unit U shows every version of FILE (bmlineup.cpp)
     bmunit U E KEEP ID PID JID IID SX SY EX EY   attack films: unit U becomes that version on SX,SY, unarmed enemy E on
                            EX,EY, everybody else leaves the map (KEEP stays hidden so that the phase goes on)
     film NAME|-|gap N      capture every other frame as NAME_<nnn>.ppm, stop, tiles between the two at the attack
     log TEXT               print TEXT
     quit                   exit(0)
   Game memory used: lbl_803CAB38 (+0x11 phase side, +0x12 turn, +0x934/+0x938 cursor tile as f32),
   lbl_804CB810 (unit table, 0x3F0 bytes per unit: +0xEC person, +0xF4 team (side at +8),
   +0x102/+0x103 x/y, +0x10C flags, +0x114 hp). */
#include "fe10/rewind.h"
#include "fe10/restart.h"
#include "fe10/checkpoints.h"
#include "fe10/input.h"
#include <cmath>
extern "C" void fe10_leave_dump(const char* label);
extern "C" int fe10_proc_running(uint32_t script);
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <algorithm>
#include <utility>
#include <map>
#include <set>
#include <unistd.h>

#include "fe10/endian.h"
#include "fe10/names.h"

extern "C" {
extern uint8_t lbl_803CAB38[];
extern uint8_t lbl_803E7320[];   /* target list of the attack selection, see aimTarget */
extern uint8_t* lbl_804CB810;
extern uint32_t lbl_803CA870[];  /* [0]: unit whose command menu is open */
extern uint32_t lbl_804CB860;   /* map object (sceneryRootGet) */
extern uint8_t lbl_803EC898[];
}

/* entries of the last menu the game opened (rK menuNodeCreate), for act */
static std::vector<std::string> gMenu;
static int gMenuSerial;
static bool gTutNo;   /* tutno */
static bool gDrawn;   /* drawn */
static int gMarkSerial;
static bool gCantoDone;
static signed char* gMenuCur;   /* cursor of the menu opened last (MenuProc::cur) */
static int gMenuSerialCur = -1;
static int downsTo(int idx);
static int gPickIdx;
static int gMapStart;   /* counts map starts (preparations Fight, chapter-start need): winafter's turn base */
static std::vector<std::string> gBaseMenu;   /* the base camp menu (stays open under its prompts) */
static signed char* gBaseCur;   /* the Wait after an attack was taken (Canto) */

extern "C" int fe10_rng_force;   /* rnglow */
extern "C" int fe10_blink_pin;   /* blinkpin */
extern "C" uint8_t lbl_804CB830;   /* map mode, 1 = fog of war (docs/formats/maps_events.md) */
extern "C" int scriptDoorOpen(int x, int y);   /* script DoorOpen */
extern "C" int scriptInstantDoorOpen(int x, int y);   /* script InstantDoorOpen */
extern "C" int scriptTBoxOpen(int x, int y);   /* script TBoxOpen */
extern "C" int scriptSetWeather(uint8_t kind);
extern "C" int scriptSetWeatherAlpha(int from, int to, int ms);
extern "C" int scriptSet(const char* name);   /* script set(): setflag */
extern "C" int soundBgmStartInSlot(int slot, const char* name, float ms);   /* play into pool A slot */
extern "C" void* fe10_alloc(unsigned long size, unsigned long align);
extern "C" int gameTimeCounterGet(void);
extern "C" void randSeedSet(int32_t seed);
extern "C" uint32_t lbl_804CB5D8;   /* randStir state */
extern "C" uint16_t lbl_804CB5D0[3];   /* rngset: game RNG state (rD fn_80089AA8.cpp, seeded from OSGetTick at boot) */
extern "C" int fe10_statedump(const char* path, const char* label, int frame);   /* statedump.cpp */
extern "C" void fe10_statedump_tick(int frame);
extern "C" bool fe10_lineup_step(uint8_t* unitTable, uint8_t* unit, const char* path);   /* bmlineup.cpp */
extern "C" void fe10_lineup_trace(uint8_t* unitTable, int frame);
extern "C" void fe10_bmunit(uint8_t* table, const char* text);   /* bmlineup.cpp: attack films */
extern "C" void fe10_film(const char* name);
extern "C" void fe10_film_gap(float tiles);
extern "C" void fe10_film_tick(uint8_t* table);
extern "C" int fe10_verify_cmd(const char* op, const char* text);   /* verify.cpp */
namespace {
struct Cmd {
    std::string op;
    long long a = 0, b = 0, c = 0, d = 0, e = 0, f = 0;   /* long long: person addresses 0x8xxxxxxx do not fit a Windows (LLP64) long */
    std::string text;
};
std::vector<Cmd> gCmds;
std::set<int> gUnreach;   /* unit*1000+enemy: enemies the approach never gets closer to */
size_t gPc;
bool gActive, gLoaded;
int gFrame = -1;
bool gGuard;   /* guard command, see guardFrame */
std::set<int> gKeep;   /* keep command, see keepFrame */
/* current step state */
int gWait;          /* frames to idle */
uint32_t gHold;     /* mask being held */
int gHoldLeft;
bool gTrigDone;
int gStepFrames;    /* frames spent in the current step */
int gStable;        /* side: frames the side matched */
int gTries;         /* cursor: presses without movement */
int gLastX = -999, gLastY = -999;
uint32_t gLastMask;
int gSettle;        /* cursor: frames to wait after a press */
bool gShotReq;
int gShotStart, gShotCount;
/* d-pad masks for +x, -x, +y, -y (sideways remote) */
uint32_t gDir[4] = {0x4, 0x8, 0x1, 0x2};

void load() {
    gLoaded = true;
    const char* path = getenv("FE10_BOT");
    if (!path) return;
    FILE* f = fopen(path, "r");
    if (!f) {
        fprintf(stderr, "fe10-bot: cannot open %s\n", path);
        return;
    }
    char line[512];
    while (fgets(line, sizeof line, f)) {
        char* s = line;
        while (*s == ' ' || *s == '\t') s++;
        size_t n = strlen(s);
        while (n && (s[n - 1] == '\n' || s[n - 1] == '\r' || s[n - 1] == ' ')) s[--n] = 0;
        if (!*s || *s == '#') continue;
        Cmd c;
        char op[32] = {0};
        sscanf(s, "%31s", op);
        c.op = op;
        const char* rest = s + strlen(op);
        while (*rest == ' ') rest++;
        c.text = rest;
        char* e;
        c.a = strtoll(rest, &e, 0);
        c.b = strtoll(e, &e, 0);
        c.c = strtoll(e, &e, 0);
        c.d = strtoll(e, &e, 0);
        c.e = strtoll(e, &e, 0);
        c.f = strtoll(e, &e, 0);
        gCmds.push_back(c);
    }
    fclose(f);
    gActive = true;
    fprintf(stderr, "fe10-bot: %zu commands from %s\n", gCmds.size(), path);
}

uint8_t* unitPtr(int i) {
    if (i < 1 || i > 0xFE || !lbl_804CB810) return nullptr;
    return lbl_804CB810 + (size_t)(i - 1) * 0x3F0;
}
bool unitAlive(int i) {
    uint8_t* u = unitPtr(i);
    return u && *(uint32_t*)(u + 0xEC) != 0;
}
int unitSide(uint8_t* u) {
    uint32_t t = *(uint32_t*)(u + 0xF4);
    /* while a save loads, the slot holds file data that is not a pointer yet */
    if (!((t >= 0x80000000u && t < 0x81800000u) || (t >= 0x84000000u && t < 0x88000000u) || (t >= 0x90000000u && t < 0x94000000u))) return -1;
    return ((uint8_t*)fe10_p32(t))[8];
}
void cursorPos(int& x, int& y) {
    x = (int)floorf(*(float*)(lbl_803CAB38 + 0x934));
    y = (int)floorf(*(float*)(lbl_803CAB38 + 0x938));
}
int phaseSide() { return lbl_803CAB38[0x11]; }
bool occupied(int x, int y, int except = 0) {
    for (int i = 1; i <= 0xFE; i++) {
        if (i == except) continue;
        uint8_t* u = unitPtr(i);
        if (u && *(uint32_t*)(u + 0xEC) && (int8_t)u[0x102] == x && (int8_t)u[0x103] == y) return true;
    }
    return false;
}
void dump() {
    int cx, cy;
    cursorPos(cx, cy);
    fprintf(stderr, "fe10-bot: frame %d side %d cursor %d,%d\n", gFrame, phaseSide(), cx, cy);
    for (int i = 1; i <= 0xFE; i++) {
        uint8_t* u = unitPtr(i);
        if (!u || !*(uint32_t*)(u + 0xEC)) continue;
        int items = 0;   /* item slots +0x1BC, 0x28 bytes each, first word the item data */
        while (items < 7 && *(uint32_t*)(u + 0x1BC + items * 0x28)) items++;
        fprintf(stderr, "fe10-bot:   unit %3d side %d at %d,%d hp %d flags %#x person %#x items %d lv %d exp %d slot0 %02x%02x%02x%02x stats %d %d %d %d %d %d %d %d %s\n", i, unitSide(u),
                (int8_t)u[0x102], (int8_t)u[0x103], (int8_t)u[0x114], *(uint32_t*)(u + 0x10C), *(uint32_t*)(u + 0xEC), items, u[0xFE], u[0xFF],
                u[0x1BC + 4], u[0x1BC + 5], u[0x1BC + 6], u[0x1BC + 7], (int8_t)u[0x119], (int8_t)u[0x11A], (int8_t)u[0x11B],
                (int8_t)u[0x11C], (int8_t)u[0x11D], (int8_t)u[0x11E], (int8_t)u[0x11F], (int8_t)u[0x120],
                (const char*)fe10_p32(*(uint32_t*)fe10_p32(*(uint32_t*)(u + 0xEC))));   /* PersonData +0: PID */
        if (getenv("FE10_BOT_RAW")) { fprintf(stderr, "fe10-bot:     raw"); for (int k = 0; k < 0x3F0; k++) fprintf(stderr, "%s%02x", k % 16 ? "" : " ", u[k]); fprintf(stderr, "\n"); }
    }
}
void next() {
    gPc++;
    gStepFrames = 0;
    gStable = 0;
    gTries = 0;
    gSettle = 0;
    gLastMask = 0;
}
/* failure inside a block: continue after the next "endblock" (or with the next command) */
void skipBlock() {
    for (size_t i = gPc + 1; i < gCmds.size(); i++)
        if (gCmds[i].op == "endblock") {
            gPc = i;
            break;
        }
    next();
}
void press(uint32_t m, int hold) {
    static const bool log = getenv("FE10_BOT_PRESSLOG") != NULL;   /* replay the presses elsewhere (Dolphin, ORACLE.md) */
    if (log) fprintf(stderr, "fe10-bot: press %#x frame %d\n", m, gFrame);
    gHold = m;
    gHoldLeft = hold;
    gTrigDone = false;
}
/* one cursor step toward (tx, ty); true when there */
int cursorStep(int tx, int ty, bool allowOk) {
    int cx, cy;
    cursorPos(cx, cy);
    if (gSettle > 0) {
        gSettle--;
        return 0;
    }
    if (gLastMask) {
        int dx = cx - gLastX, dy = cy - gLastY;
        if (dx || dy) {
            gTries = 0;
        } else {
            gTries++;
        }
        gLastMask = 0;
    }
    if (cx == tx && cy == ty) return 1;
    if (gTries > 6) {
        static int okTries;
        if (allowOk && okTries < 20) {   /* a dialog or banner may hold the input: OK once, then try again */
            okTries++;
            fprintf(stderr, "fe10-bot: cursor stuck at %d,%d (target %d,%d), OK\n", cx, cy, tx, ty);
            gTries = 0;
            press(0x100, 4);
            gSettle = 60;
            return 0;
        }
        okTries = 0;
        gTries = 0;
        fprintf(stderr, "fe10-bot: cursor stuck at %d,%d (target %d,%d), giving up\n", cx, cy, tx, ty);
        return 2;
    }
    int k = cx < tx ? 0 : cx > tx ? 1 : cy < ty ? 2 : 3;
    gLastX = cx;
    gLastY = cy;
    gLastMask = gDir[k];
    press(gDir[k], 2);
    gSettle = 14;
    return 0;
}
struct QP { uint32_t mask; int hold, after; };
std::vector<QP> gQueue;
int gQueueWait;
void queue(uint32_t m, int hold, int after) { gQueue.push_back({m, hold, after}); }
int dist(int ax, int ay, int bx, int by) { return abs(ax - bx) + abs(ay - by); }
/* path cost from (tx, ty) to every tile over the battle map (lbl_803EC898): terrain id at
   +0x100D, per-terrain cost of the selected unit's movement type at +0x15294 (0x7fff blocked),
   open sides per tile at +0x508E (8 up, 2 right, 4 down, 1 left); enemy-held tiles block */
void pathField(int tx, int ty, int mySide, std::vector<int>& D, bool useWalls) {
    const int INF = 1 << 29;
    D.assign(64 * 64, INF);
    int W = *(int32_t*)lbl_803EC898, H = *(int32_t*)(lbl_803EC898 + 4);
    if (W <= 0 || W > 64) W = 64;
    if (H <= 0 || H > 64) H = 64;
    std::vector<int> blocked(64 * 64, 0);
    for (int i = 1; i <= 0xFE; i++) {
        uint8_t* v = unitPtr(i);
        if (!v || !*(uint32_t*)(v + 0xEC) || unitSide(v) == mySide) continue;
        int x = (int8_t)v[0x102], y = (int8_t)v[0x103];
        if (x >= 0 && y >= 0 && x < 64 && y < 64 && !(x == tx && y == ty)) blocked[x + y * 64] = 1;
    }
    auto cost = [&](int x, int y) {
        uint8_t ter = lbl_803EC898[0x100D + x + y * 64];
        return (int)*(uint16_t*)(lbl_803EC898 + 0x15294 + 2 * ter);
    };
    std::vector<std::pair<int, int>> heap;   /* (-dist, idx) max-heap as min-heap */
    D[tx + ty * 64] = 0;
    heap.push_back({0, tx + ty * 64});
    static const int dx[4] = {0, 1, 0, -1}, dy[4] = {-1, 0, 1, 0}, bit[4] = {8, 2, 4, 1};
    while (!heap.empty()) {
        std::pop_heap(heap.begin(), heap.end());
        auto [nd, idx] = heap.back();
        heap.pop_back();
        int d = -nd;
        if (d > D[idx]) continue;
        int x = idx % 64, y = idx / 64;
        for (int k = 0; k < 4; k++) {
            int nx = x + dx[k], ny = y + dy[k];
            if (nx < 0 || ny < 0 || nx >= W || ny >= H) continue;
            int ni = nx + ny * 64;
            /* D grows from the target, so the unit walks ni -> idx: the side of ni facing idx must be
               open (ledges are one-way) */
            if (useWalls && !(*(uint16_t*)(lbl_803EC898 + 0x508E + 2 * ni) & bit[(k + 2) & 3])) continue;
            if (blocked[ni]) continue;
            int c = cost(nx, ny);
            if (c >= 0x7fff || c <= 0) continue;
            if (d + c < D[ni]) {
                D[ni] = d + c;
                heap.push_back({-(d + c), ni});
                std::push_heap(heap.begin(), heap.end());
            }
        }
    }
}

/* act U RMIN RMAX: select unit U, attack the nearest alive enemy from a tile in weapon range,
   or else move as close to it as the move range allows and Wait */
/* the base camp menu opened (it lists Library and Save) since the chapter started: the chapter is
   over, continue at the next "label tail" (need, nextturn) */
#define SH queue(0xFFFFFFFCu, 0, 2)
static bool prepCheck() {   /* battle preparations (Choose Units ... Save|Fight): save into the slot below the cursor, then Fight */
        static int prepSerial = -1;
        int iSave = -1, iFight = -1;
        for (size_t k = 0; k < gMenu.size(); k++) { if (gMenu[k] == "Save") iSave = (int)k; if (gMenu[k] == "Fight") iFight = (int)k; }
        if (iFight >= 0 && gMenuSerial != prepSerial) {
            prepSerial = gMenuSerial;
            fprintf(stderr, "fe10-bot: battle preparations: Fight (frame %d)\n", gFrame);
            gMapStart++;
            /* the menu keeps its last cursor, so no index walking: + (Start) is the Fight shortcut,
               its "Fight?" prompt starts on Yes. (Saving here: FE10_BOT_PREPSAVE=1, cursor at the top only.) */
            queue(0, 0, 300); SH;
            if (iSave >= 0 && gFrame > 20000) {
                /* reached through play (not loaded from a prep save): the menu is fresh, cursor on top;
                   save into the slot below the cursor (its prompt starts on No, left is Yes) */
                queue(0, 0, 600);   /* the menu slides in: earlier downs were lost and OK opened Choose Units */
                for (int k = downsTo(iSave); k > 0; k--) { queue(0x1, 6, 80); }   /* from the live cursor */
                SH; queue(0x100, 4, 400); SH; queue(0x1, 6, 80); queue(0x100, 4, 300); SH;
                queue(0x8, 4, 60); queue(0x100, 4, 900); SH; queue(0x100, 4, 300); queue(0x200, 4, 300); SH;
            }
            queue(0x10, 4, 300); SH; queue(0x100, 4, 300); SH;
            prepSerial = gMenuSerial;
            return true;
        }
        return false;
}
#undef SH
static int gChapterSerial = -1;
static int gActTurn = -1;   /* turn counter at the last act of this player phase (-1: no act since nextturn) */
static bool baseJump() {
    bool base = false, save = false;
    for (auto& m : gMenu) { if (m == "Library") base = true; if (m == "Save") save = true; }
    if (!base || !save || gMenuSerial == gChapterSerial) return false;
    for (size_t i = gPc + 1; i < gCmds.size(); i++)
        if (gCmds[i].op == "label" && gCmds[i].text == "tail") {
            fprintf(stderr, "fe10-bot: base camp, skipping to the tail (frame %d)\n", gFrame);
            gPc = i;
            gChapterSerial = gMenuSerial;
            next();
            return true;
        }
    return false;
}
/* act: attacks that took no hp off their target (no damage, or a miss). That unit then prefers any
   other enemy; the others may still try this one. Keyed by person records, so a unit index reused by
   the next chapter does not inherit it. */
struct ActHit { int me, target; uint32_t mePerson, targetPerson; int hp; };
ActHit gActHit;   /* the last attack, not checked yet (me 0: none) */
std::set<std::pair<uint32_t, uint64_t>> gNoDamage;   /* attacker person, target person << 8 | target index */
std::pair<uint32_t, uint64_t> noDamageKey(uint32_t who, uint32_t target, int idx) { return {who, (uint64_t)target << 8 | (unsigned)idx}; }
void actCheckHit() {
    if (!gActHit.me) return;
    uint8_t* t = unitPtr(gActHit.target);
    if (t && *(uint32_t*)(t + 0xEC) == gActHit.targetPerson && (int8_t)t[0x114] == gActHit.hp) {
        gNoDamage.insert(noDamageKey(gActHit.mePerson, gActHit.targetPerson, gActHit.target));
        fprintf(stderr, "fe10-bot: act %d: no damage to unit %d (hp %d), prefers other targets from now on\n", gActHit.me, gActHit.target, gActHit.hp);
    }
    gActHit.me = 0;
}

/* act, before each OK of an attack: in the game's target selection, move the highlight onto the
   intended target (the game starts on the first of its list, not always that one). The list
   (lbl_803E7320: count, then 0x24-byte entries at +8: s8 x, s8 y, u8 unit) is a ring, d-pad 0x4 is
   the next entry, and the map cursor stands on the highlighted one (gridSelectorCursorUpdate, cursorProcSpawn); in
   the menus before it the cursor is on the attacker. A target out of the weapon's reach is not in
   the list: the game's choice is attacked then, and remembered as the target. */
int gAimLeft;
void aimTarget() {
    if (!gActHit.me) return;
    int cx, cy, n = *(int*)lbl_803E7320, on = 0;
    bool listed = false;
    cursorPos(cx, cy);
    for (int i = 0; i < n && i < 128; i++) {
        const uint8_t* e = lbl_803E7320 + 8 + i * 0x24;
        if ((int8_t)e[0] == cx && (int8_t)e[1] == cy) on = e[2];
        if (e[2] == gActHit.target) listed = true;
    }
    uint8_t* t = on ? unitPtr(on) : nullptr;
    if (!t || on == gActHit.target || unitSide(t) != 1) return;
    if (listed && gAimLeft-- > 0) {
        gQueue.insert(gQueue.begin(), {{0x4, 4, 20}, {0xFFFFFFFBu, 0, 0}});
        return;
    }
    fprintf(stderr, "fe10-bot: act %d: unit %d is not selectable, attacks unit %d\n", gActHit.me, gActHit.target, on);
    gActHit.target = on, gActHit.targetPerson = *(uint32_t*)(t + 0xEC), gActHit.hp = (int8_t)t[0x114];
}

void actStep(const Cmd& c) {
    static int ph, origX, origY, tIdx, menuSerial0, waitMenu, wrongUnit;
    static size_t ci;
    static std::vector<std::pair<int, int>> cand;
    const bool go = c.op == "goto";   /* goto U X Y: walk unit U toward tile X,Y (Seize / Arrive when the menu offers it) */
    static bool stay;   /* no enemy left: the unit just waits */
    int me = (int)c.a, rmin = c.b > 0 ? (int)c.b : 1, rmax = c.c > 0 ? (int)c.c : rmin;
    if (go) rmin = rmax = 99;
    if (go && c.f && lbl_803CAB38[0x10] != c.f) { next(); return; }   /* goto U X Y PERSON MINHP CHAPTER: only in that chapter (GameData +0x10) */
    const bool hold = !go && c.f > 0;
    uint8_t* u = unitPtr(me);
    if (gStepFrames == 1) { ph = 0; wrongUnit = 0; actCheckHit(); }
    if (!u || !*(uint32_t*)(u + 0xEC) || unitSide(u) != 0 || (*(uint32_t*)(u + 0x10C) & 0x4010) || (go && c.d && *(uint32_t*)(u + 0xEC) != (uint32_t)c.d)) {   /* goto U X Y PERSON: only while U is that person (chapter changed) */
        if (u && *(uint32_t*)(u + 0xEC) && unitSide(u) != 0 && gStepFrames == 1) fprintf(stderr, "fe10-bot: act: unit %d is not a player unit\n", me);
        else fprintf(stderr, "fe10-bot: act: unit %d not present\n", me);
        next();
        return;
    }
    if (gStepFrames == 1 && c.e > 0 && (int8_t)u[0x114] < c.e) {   /* MINHP: hold back */
        fprintf(stderr, "fe10-bot: act %d: hp %d below %lld, stays\n", me, (int8_t)u[0x114], c.e);
        next();
        return;
    }
    if (gStepFrames == 1 && phaseSide() == 0 && (*(uint32_t*)(u + 0x10C) & 1)) {
        fprintf(stderr, "fe10-bot: act %d: already acted\n", me);
        next();
        return;
    }
    int ux = (int8_t)u[0x102], uy = (int8_t)u[0x103];
    switch (ph) {
    case 0: {   /* cursor onto the unit, select */
        int r = cursorStep(ux, uy, true);
        if (r == 2) { next(); return; }
        if (r == 1) { queue(0x100, 4, 70); ph = 10; }
        return;
    }
    case 10: {   if (getenv("FE10_BOT_SHOTS")) gShotReq = true;
                 /* probe: does the d-pad move the cursor (move mode) or is a Yes/No prompt up
                    (the "Using Items" tutorial offer for a wounded unit)? */
        int cx, cy;
        cursorPos(cx, cy);
        origX = cx;
        origY = cy;
        queue(gDir[0], 2, 20);
        ph = 11;
        return;
    }
    case 11: {   /* right did not move the cursor: blocked there, or a prompt; try left */
        int cx, cy;
        cursorPos(cx, cy);
        if (cx == origX && cy == origY) {
            queue(gDir[1], 2, 20);
            ph = 12;
            return;
        }
        ph = 1;
        return;
    }
    case 12: {
        int cx, cy;
        cursorPos(cx, cy);
        if (cx == origX && cy == origY) {   /* neither moved: the Yes/No prompt; right = No */
            fprintf(stderr, "fe10-bot: act %d: prompt, No\n", me);
            queue(gDir[0], 2, 20);
            queue(0x100, 4, 90);
        }
        ph = 1;
        return;
    }
    case 1: {   /* target and candidate tiles */
        int best = 1 << 30;
        stay = false;
        tIdx = 0;
        if (!go) {
        for (int i = 1; i <= 0xFE; i++) {
            uint8_t* v = unitPtr(i);
            if (!v || !*(uint32_t*)(v + 0xEC) || unitSide(v) != 1 || (int8_t)v[0x114] <= 0) continue;
            if (c.d > 0 && i == c.d) continue;   /* act U RMIN RMAX AVOID: leave that unit to the others */
            if (c.f < 0 && i != -c.f) continue;   /* HOLD -E: go after enemy E and nothing else */
            if (c.f >= 0 && gUnreach.count(me * 1000 + i)) continue;   /* this unit cannot get there */
            int d = dist(ux, uy, (int8_t)v[0x102], (int8_t)v[0x103]);
            if (!hold) {   /* by walking cost; enemies with no path (closed rooms) last */
                std::vector<int> P;
                pathField((int8_t)v[0x102], (int8_t)v[0x103], unitSide(u), P, true);
                int pc = P[ux + uy * 64];
                d = pc < (1 << 29) ? pc : 1000 + d;
            }
            if (gNoDamage.count(noDamageKey(*(uint32_t*)(u + 0xEC), *(uint32_t*)(v + 0xEC), i))) d += 2000;
            if (*(uint32_t*)(v + 0x10C) & 0x2) d -= 900;   /* it carries one of ours off (2-1 Leanne): first */
            if (d < best) best = d, tIdx = i;
        }
        if (!tIdx) {
            /* nothing to fight: Wait in place, so the turn still ends by itself (survive maps, Part 2) */
            fprintf(stderr, "fe10-bot: act %d: no enemy left, Wait\n", me);
            stay = true;
            rmin = rmax = 99;
        }
        }
        origX = ux;
        origY = uy;
        cand.clear();
        std::vector<std::pair<int, int>> app;
        auto scan = [&](int tx, int ty) {
            for (int y = uy - 9; y <= uy + 9; y++)
                for (int x = ux - 9; x <= ux + 9; x++) {
                    if (x < 0 || y < 0 || x >= 64 || y >= 64 || dist(x, y, ux, uy) > 9 || occupied(x, y, me)) continue;
                    /* reachable: Map.cost (+0x710E), the move cost layer the game fills when the unit is
                       selected (-1 outside the range) */
                    if (!(x == ux && y == uy) && *(int16_t*)(lbl_803EC898 + 0x710E + 2 * (x + y * 64)) < 0) continue;
                    int d = dist(x, y, tx, ty);
                    bool inRange = d >= rmin && d <= rmax;
                    if (inRange && d == 1) {   /* melee: the side between the tiles must be open (fences) */
                        uint16_t open = *(uint16_t*)(lbl_803EC898 + 0x508E + 2 * (x + y * 64));
                        int b = tx > x ? 2 : tx < x ? 1 : ty > y ? 4 : 8;
                        if (!(open & b)) inRange = false;
                    }
                    if (inRange && c.d > 0) {   /* AVOID: no tile from which the game could offer that unit as the target */
                        uint8_t* av = unitPtr((int)c.d);
                        if (av && *(uint32_t*)(av + 0xEC) && (int8_t)av[0x114] > 0) {
                            int da = dist(x, y, (int8_t)av[0x102], (int8_t)av[0x103]);
                            if (da <= std::max(rmax, 2)) inRange = false;   /* also out of its 1-2 reach */
                        }
                    }
                    if (inRange) cand.push_back({x, y});
                    else if (!(x == ux && y == uy)) app.push_back({x, y});
                }
        };
        if (hold) {   /* HOLD: attack the nearest enemy reachable this turn, else stay */
            std::vector<std::pair<int, int>> foes;
            for (int i = 1; i <= 0xFE; i++) {
                uint8_t* v = unitPtr(i);
                if (!v || !*(uint32_t*)(v + 0xEC) || unitSide(v) != 1 || (int8_t)v[0x114] <= 0) continue;
                if (c.d > 0 && i == c.d) continue;
                if (c.f > 1 && i != c.f) continue;
                foes.push_back({dist(ux, uy, (int8_t)v[0x102], (int8_t)v[0x103]), i});
            }
            std::sort(foes.begin(), foes.end());
            for (auto& fo : foes) {
                uint8_t* v = unitPtr(fo.second);
                cand.clear();
                app.clear();
                scan((int8_t)v[0x102], (int8_t)v[0x103]);
                if (!cand.empty()) { tIdx = fo.second; best = fo.first; break; }
            }
            if (cand.empty()) {
                fprintf(stderr, "fe10-bot: act %d: hold, no enemy in reach\n", me);
                queue(0x200, 4, 30);
                queue(0x200, 4, 30);
                next();
                return;
            }
            app.clear();
        }
        uint8_t* t = (go || stay) ? nullptr : unitPtr(tIdx);
        int tx = go ? (int)c.b : stay ? ux : (int8_t)t[0x102], ty = go ? (int)c.c : stay ? uy : (int8_t)t[0x103];
        if (!hold) scan(tx, ty);
        std::sort(cand.begin(), cand.end(), [&](auto& a, auto& b) { return dist(a.first, a.second, ux, uy) < dist(b.first, b.second, ux, uy); });
        std::vector<int> D;
        pathField(tx, ty, unitSide(u), D, true);
        if (D[ux + uy * 64] >= (1 << 29)) pathField(tx, ty, unitSide(u), D, false);   /* walls bits read wrong? */
        bool havePath = D[ux + uy * 64] < (1 << 29);
        fprintf(stderr, "fe10-bot: act %d: path cost to target %d\n", me, havePath ? D[ux + uy * 64] : -1);
        std::sort(app.begin(), app.end(), [&](auto& a, auto& b) {
            int da = havePath ? D[a.first + a.second * 64] : dist(a.first, a.second, tx, ty);
            int db = havePath ? D[b.first + b.second * 64] : dist(b.first, b.second, tx, ty);
            /* closer to the target first; on a tie the tile farther from the unit (walls make
               the straight line a dead end, so keep moving) */
            return da != db ? da < db : dist(a.first, a.second, ux, uy) > dist(b.first, b.second, ux, uy);
        });
        if (havePath) {   /* only tiles that get closer along the path */
            int dm = D[ux + uy * 64];
            app.erase(std::remove_if(app.begin(), app.end(), [&](auto& a) { return D[a.first + a.second * 64] >= dm; }), app.end());
        }
        if (c.f < 0 && cand.empty() && (!havePath || app.empty())) {   /* -E: walled in; leave the turn to the next command (act U ... 1) */
            fprintf(stderr, "fe10-bot: act %d: no way toward unit %d\n", me, tIdx);
            queue(0x200, 4, 30);
            queue(0x200, 4, 30);
            next();
            return;
        }
        if (app.size() > 40) app.resize(40);
        cand.insert(cand.end(), app.begin(), app.end());
        if (cand.empty() || cand.back() != std::make_pair(ux, uy)) cand.push_back({ux, uy});   /* last resort: stay */
        ci = 0;
        fprintf(stderr, "fe10-bot: act %d at %d,%d: target unit %d at %d,%d (distance %d), %zu tiles\n", me, ux, uy, tIdx, tx, ty, best, cand.size());
        ph = 2;
        return;
    }
    case 2: {   /* cursor to the candidate, OK */
        if (ci >= cand.size()) {
            fprintf(stderr, "fe10-bot: act %d: no tile accepted\n", me);
            for (int i = 0; i < 3; i++) queue(0x200, 4, 30);
            next();
            return;
        }
        int r = cursorStep(cand[ci].first, cand[ci].second, false);
        if (r == 2) { ci++; return; }
        if (r == 1) {
            if (getenv("FE10_BOT_SHOTS")) gShotReq = true;
            menuSerial0 = gMenuSerial;
            waitMenu = 0;
            queue(0x100, 4, 10);
            ph = 40;
        }
        return;
    }
    case 40: {   /* the command menu opens when the tile is accepted */
        if (gMenuSerial != menuSerial0) {
            queue(0, 0, 30);
            ph = 4;
        } else if (++waitMenu > 150) {   /* out of range: next tile */
            ci++;
            ph = 2;
        }
        return;
    }
    case 3: {   /* accepted? The position is only committed with the command, so probe: in
                   move mode d-pad left moves the map cursor, with the command menu up it does not */
        int cx, cy;
        cursorPos(cx, cy);
        gLastX = cx;
        gLastY = cy;
        queue(gDir[1], 2, 25);
        ph = 30;
        return;
    }
    case 30: {
        if (getenv("FE10_BOT_SHOTS")) gShotReq = true;
        int cx, cy;
        cursorPos(cx, cy);
        if (getenv("FE10_BOT_SHOTS")) fprintf(stderr, "fe10-bot: act probe tile %d,%d: cursor %d,%d -> %d,%d\n", cand[ci].first, cand[ci].second, gLastX, gLastY, cx, cy);
        if (cx == cand[ci].first - 1 && cy == cand[ci].second) {   /* the probe moved it: still in move mode, out of range */
            ci++;
            ph = 2;
            return;
        }
        queue(0, 0, 40);
        ph = 4;
        return;
    }
    case 4: {
        if (lbl_803CA870[0] != (uint32_t)(uintptr_t)u && wrongUnit++ < 2) {   /* OK was pressed on another unit */
            fprintf(stderr, "fe10-bot: act %d: another unit is selected, again\n", me);
            for (int i = 0; i < 3; i++) queue(0x200, 4, 40);
            ph = 0;
            return;
        }
        uint8_t* t = unitPtr(tIdx);
        ux = cand[ci].first;
        uy = cand[ci].second;
        int d = t ? dist(ux, uy, (int8_t)t[0x102], (int8_t)t[0x103]) : 99;
        bool att = t && *(uint32_t*)(t + 0xEC) && d >= rmin && d <= rmax;
        if (att && d == 1) {
            uint16_t open = *(uint16_t*)(lbl_803EC898 + 0x508E + 2 * (ux + uy * 64));
            int tx2 = (int8_t)t[0x102], ty2 = (int8_t)t[0x103];
            int b = tx2 > ux ? 2 : tx2 < ux ? 1 : ty2 > uy ? 4 : 8;
            if (!(open & b)) att = false;
        }
        int ai = -1, wi = -1, si = -1;
        for (size_t i = 0; i < gMenu.size(); i++) {
            if (gMenu[i] == "Attack") ai = (int)i;
            if (gMenu[i] == "Wait") wi = (int)i;
            if (gMenu[i] == "Seize" || gMenu[i] == "Arrive" || gMenu[i] == "Escape") si = (int)i;   /* C0102 (1-1): Micaiah arrives */
        }
        if (si >= 0 && !att) { fprintf(stderr, "fe10-bot: act %d: %s at %d,%d\n", me, gMenu[si].c_str(), ux, uy); wi = si; }
        if (att && ai < 0) {   /* not attackable from here after all: back to move mode, next tile */
            fprintf(stderr, "fe10-bot: act %d: no Attack in the menu at %d,%d, next tile\n", me, ux, uy);
            static int noAttShots;
            if (noAttShots < 6) { noAttShots++; queue(0xFFFFFFFCu, 0, 2); }
            queue(0x200, 4, 60);
            ci++;
            ph = 2;
            return;
        }
        if (att) {
            fprintf(stderr, "fe10-bot: act %d: attack unit %d from %d,%d\n", me, tIdx, ux, uy);
            fprintf(stderr, "fe10-bot: did %d %d %d %d %d rng %04x%04x%04x\n", me, ux, uy, ai, tIdx, lbl_804CB5D0[0], lbl_804CB5D0[1], lbl_804CB5D0[2]);
            gActHit = {me, tIdx, *(uint32_t*)(u + 0xEC), *(uint32_t*)(t + 0xEC), (int8_t)t[0x114]};
            queue(0xFFFFFFFFu, 0, 3);
            for (int i = 0; i < ai; i++) queue(0x1, 4, 40);
            gAimLeft = 16;
            for (int i = 0; i < 4; i++) { queue(0xFFFFFFFBu, 0, 0); queue(0x100, 4, 50); queue(0xFFFFFFFFu, 0, 3); }   /* Attack, weapon, target, confirm */
            queue(0xFFFFFFFEu, 0, 900);
            for (int i = 0; i < 8; i++) queue(0xFFFFFFFDu, 4, 120);  /* battle, exp, level up; no OK on the map afterwards */
        } else {
            fprintf(stderr, "fe10-bot: act %d: moved to %d,%d, Wait\n", me, ux, uy);
            {   /* the same stop toward the same target twice: the game will not let us through */
                static std::map<int, int> last;
                int key = me * 1000 + tIdx, pos = ux + uy * 64;
                auto it = last.find(key);
                if (it != last.end() && it->second == pos && !gUnreach.count(key)) {
                    gUnreach.insert(key);
                    fprintf(stderr, "fe10-bot: unit %d looks unreachable for unit %d, skipped from now on\n", tIdx, me);
                }
                last[key] = pos;
            }
            if (getenv("FE10_BOT_SHOTS")) gShotReq = true;
            queue(0xFFFFFFFFu, 0, 5);
            if (wi < 0) wi = (int)gMenu.size() - 1;   /* Wait is the last entry */
            fprintf(stderr, "fe10-bot: did %d %d %d %d 0 rng %04x%04x%04x\n", me, ux, uy, wi, lbl_804CB5D0[0], lbl_804CB5D0[1], lbl_804CB5D0[2]);
            for (int i = 0; i < wi; i++) queue(0x1, 4, 40);
            queue(0xFFFFFFFFu, 0, 3);
            queue(0xFFFFFFFFu, 0, 5);
            queue(0x100, 4, 90);
            queue(0xFFFFFFFFu, 0, 5);
            if (si >= 0 && wi == si) {   /* Seize asks again: left is Yes; then the chapter-end events */
                queue(0xFFFFFFFCu, 0, 2); queue(0x8, 4, 60); queue(0x100, 4, 300); queue(0xFFFFFFFCu, 0, 2);
                next();
                return;
            }
        }
        for (int i = 0; i < 3; i++) queue(0x200, 4, 30);
        next();
        return;
    }
    }
}
void step() {
    if (!gQueue.empty() || gQueueWait > 0) {
        if (gQueueWait > 0) { gQueueWait--; return; }
        QP q = gQueue.front();
        gQueue.erase(gQueue.begin());
        if (q.mask == 0xFFFFFFFFu) { if (getenv("FE10_BOT_SHOTS")) gShotReq = true; }
        else if (q.mask == 0xFFFFFFFCu) gShotReq = true;   /* screenshot */
        else if (q.mask == 0xFFFFFFFBu) aimTarget();
        else if (q.mask == 0xFFFFFFF9u) {   /* move the menu cursor to entry gPickIdx (pick) */
            std::vector<QP> w2; for (int k = downsTo(gPickIdx); k > 0; k--) w2.push_back({0x1, 4, 40});
            gQueue.insert(gQueue.begin(), w2.begin(), w2.end());
        }
        else if (q.mask == 0xFFFFFFFAu) {   /* move the menu cursor to End */
            int e = -1;
            for (size_t k = 0; k < gMenu.size(); k++) if (gMenu[k] == "End") e = (int)k;
            if (e >= 0) { std::vector<QP> w2; for (int k = downsTo(e); k > 0; k--) w2.push_back({0x1, 4, 40}); gQueue.insert(gQueue.begin(), w2.begin(), w2.end()); }
        }
        else if (q.mask == 0xFFFFFFFEu) gMarkSerial = gMenuSerial, gCantoDone = false;   /* mark */
        else if (q.mask == 0xFFFFFFFDu) {   /* OK, or cancel once a menu opened after the mark */
            int w = -1;
            bool mapMenu = false;
            for (size_t k = 0; k < gMenu.size(); k++) { if (gMenu[k] == "Wait") w = (int)k; if (gMenu[k] == "End") mapMenu = true; }
            if (gMenuSerial != gMarkSerial && w >= 0 && !mapMenu && !gCantoDone) {
                /* Canto (flying units, Part 2): after the attack the unit may move again; OK on its own tile
                   opened its menu (Order|Wait): take Wait so the turn can go on */
                fprintf(stderr, "fe10-bot: canto: Wait (did canto %d)\n", w);
                std::vector<QP> w2;
                for (int k = 0; k < w; k++) w2.push_back({0x1, 4, 40});
                w2.push_back({0x100, 4, 90});
                gQueue.insert(gQueue.begin(), w2.begin(), w2.end());
                gCantoDone = true;   /* the rest: cancel (harmless on the map) */
            } else press(gMenuSerial == gMarkSerial ? 0x100 : 0x200, 4);
        }
        else if (q.mask) press(q.mask, q.hold);
        gQueueWait = q.after;
        return;
    }
    if (gPc >= gCmds.size()) return;
    const Cmd& c = gCmds[gPc];
    gStepFrames++;
    if ((c.op == "act" || c.op == "goto" || (c.op == "pick" && c.a)) && gQueue.empty() && (baseJump() || prepCheck())) return;   /* preparations that showed up late */   /* the map ended while the turn script ran (Part 3 opens in the base) */
    if (c.op == "act" || c.op == "goto") {
        if (gStepFrames == 1 && phaseSide() == 0) gActTurn = *(uint16_t*)(lbl_803CAB38 + 0x12);
        /* watchdog: an event (talk, cut scene) can hold the act; OK through it, give up after a while */
        if (gStepFrames > 8000 && gStepFrames % 150 == 0) press(0x100, 4);
        if (gStepFrames > 30000) { fprintf(stderr, "fe10-bot: act %lld: stuck, skipped (frame %d)\n", c.a, gFrame); gQueue.clear(); next(); return; }
        actStep(c);
        return;
    }
    if (c.op == "army") {
        std::vector<Cmd> acts;
        int skip = (int)c.a;
        for (int i = 1; i <= 0xFE; i++) {
            uint8_t* u = unitPtr(i);
            if (!u || !*(uint32_t*)(u + 0xEC) || unitSide(u) != 0 || (int8_t)u[0x114] <= 0 || !(u[0x102] | u[0x103]) ||
                (*(uint32_t*)(u + 0x10C) & 0x84011) || !(*(uint32_t*)(u + 0x10C) & 0x400)) continue;
            if (!skip) skip = i;
            if (i == skip) continue;
            Cmd a;
            a.op = "act", a.a = i, a.b = 1, a.c = 2, a.f = c.b;
            acts.push_back(a);
        }
        fprintf(stderr, "fe10-bot: army: %zu units act, unit %d does not (turn %d)\n", acts.size(), skip, (int)*(uint16_t*)(lbl_803CAB38 + 0x12));
        gCmds.insert(gCmds.begin() + (long)gPc + 1, acts.begin(), acts.end());   /* invalidates c */
        next();
        return;
    }
    if (c.op == "pokemap") {
        if (lbl_804CB860) ((uint8_t*)fe10_p32(lbl_804CB860))[c.a] = (uint8_t)c.b;
        next();
        return;
    }
    if (c.op == "wait") {
        if (gStepFrames >= c.a) next();
    } else if (c.op == "waitframe") {
        if (gFrame >= c.a) next();
    } else if (c.op == "press") {
        if (gStepFrames == 1) press((uint32_t)c.a, c.b > 0 ? (int)c.b : 4);
        if (gStepFrames >= (c.b > 0 ? c.b : 4) + (c.c > 0 ? c.c : 30)) next();
    } else if (c.op == "cursor") {
        if (cursorStep((int)c.a, (int)c.b, true)) next();
    } else if (c.op == "unit" || c.op == "near" || c.op == "foe") {
        int idx = (int)c.a;
        if (c.op == "foe") {   /* foe U: neighbour tile of the alive enemy nearest to unit U */
            uint8_t* me = unitPtr(idx);
            int best = 1 << 30, bi = 0;
            for (int i = 1; me && i <= 0xFE; i++) {
                uint8_t* v = unitPtr(i);
                if (!v || !*(uint32_t*)(v + 0xEC) || unitSide(v) != 1) continue;
                if ((int8_t)v[0x114] <= 0) continue;
                int dist = abs((int8_t)v[0x102] - (int8_t)me[0x102]) + abs((int8_t)v[0x103] - (int8_t)me[0x103]);
                if (dist < best) best = dist, bi = i;
            }
            if (gStepFrames == 1) fprintf(stderr, "fe10-bot: foe of unit %d: unit %d (distance %d)\n", idx, bi, best);
            idx = bi;
        }
        uint8_t* u = unitPtr(idx);
        if (!u || !*(uint32_t*)(u + 0xEC)) {
            fprintf(stderr, "fe10-bot: unit %d not present\n", idx);
            skipBlock();
            return;
        }
        int tx = (int8_t)u[0x102], ty = (int8_t)u[0x103];
        if (c.op == "unit") {
            if (cursorStep(tx, ty, true)) next();
            return;
        }
        /* near / foe: free orthogonal neighbours by distance from the cursor; a tile the cursor
           cannot reach (wall, out of range) is skipped */
        static std::vector<std::pair<int, int>> cand;
        static size_t ci;
        if (gStepFrames == 1) {
            static const int d[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
            int cx, cy;
            cursorPos(cx, cy);
            cand.clear();
            ci = 0;
            for (auto& o : d) {
                int x = tx + o[0], y = ty + o[1];
                if (x < 0 || y < 0 || occupied(x, y, c.op == "foe" ? (int)c.a : 0)) continue;
                cand.push_back({x, y});
            }
            std::sort(cand.begin(), cand.end(), [&](auto& a, auto& b) {
                return abs(a.first - cx) + abs(a.second - cy) < abs(b.first - cx) + abs(b.second - cy);
            });
        }
        if (ci >= cand.size()) {
            fprintf(stderr, "fe10-bot: no reachable tile next to unit %d\n", idx);
            skipBlock();
            return;
        }
        int r = cursorStep(cand[ci].first, cand[ci].second, false);
        if (r == 1) next();
        else if (r == 2) ci++;
    } else if (c.op == "toward") {
        /* toward X Y [SKIP]: with a unit selected (move range shown), put the cursor on the free
           tile of the range (Map.cost +0x710E >= 0) that is closest to X,Y by walking cost
           (terrain id +0x100D, the selected unit's cost per terrain +0x15294); terrain id SKIP
           (e.g. a gap the unit can cross but not stop on) is never chosen. Then OK yourself. */
        static int bx, by;
        if (gStepFrames == 1) {
            const uint8_t* M = lbl_803EC898;
            auto cost = [&](int x, int y) -> int {
                if (x < 0 || y < 0 || x >= 64 || y >= 64) return -1;
                int v = *(const int16_t*)(M + 0x15294 + 2 * M[0x100D + x + y * 64]);
                return v <= 0 || v >= 0x7fff ? -1 : v;
            };
            std::vector<int> dist(64 * 64, 1 << 30);
            std::vector<std::pair<int, int>> q{{(int)c.a, (int)c.b}};
            dist[c.a + c.b * 64] = 0;
            for (size_t qi = 0; qi < q.size(); qi++) {   /* small grid: Bellman-Ford style relaxation */
                auto [x, y] = q[qi];
                static const int d[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
                for (auto& o : d) {
                    int nx = x + o[0], ny = y + o[1], k = cost(x, y);
                    if (nx < 0 || ny < 0 || nx >= 64 || ny >= 64 || k < 0) continue;
                    int nd = dist[x + y * 64] + k;   /* cost of entering (x, y) from (nx, ny) */
                    if (nd < dist[nx + ny * 64]) { dist[nx + ny * 64] = nd; q.push_back({nx, ny}); }
                }
            }
            int best = 1 << 30;
            bx = by = -1;
            for (int y = 0; y < 64; y++)
                for (int x = 0; x < 64; x++) {
                    int16_t r = *(const int16_t*)(M + 0x710E + 2 * (x + y * 64));
                    if (r < 0 || dist[x + y * 64] >= best) continue;
                    if (c.c && M[0x100D + x + y * 64] == c.c) continue;
                    if (occupied(x, y) && r != 0) continue;   /* r 0: the unit's own tile */
                    best = dist[x + y * 64], bx = x, by = y;
                }
            fprintf(stderr, "fe10-bot: toward %lld,%lld: tile %d,%d (remaining cost %d)\n", c.a, c.b, bx, by, best);
            if (bx < 0) { skipBlock(); return; }
        }
        int r = cursorStep(bx, by, false);
        if (r == 1) next();
        else if (r == 2) skipBlock();
    } else if (c.op == "side") {
        gStable = phaseSide() == c.a ? gStable + 1 : 0;
        if (gStable >= 90 || (c.b > 0 && gStepFrames >= c.b)) {
            if (gStable < 90) fprintf(stderr, "fe10-bot: side %lld timeout\n", c.a);
            next();
        }
    } else if (c.op == "settle") {
        /* settle [FRAMES] [TIMEOUT]: wait until the phase-start work is over before a statedump:
           the game part of every unit record (+0xEC..+0x3F0) and the phase have not changed for
           FRAMES frames (default 300). Turn-start heals (Renewal etc.) count the hp bar up and
           write the final hp only at the end, ~200 frames into the player phase
           (unitTurnStartHealQueue -> roundHpStepWriteBack -> battleResultsWriteBack; docs/port/ORACLE.md) */
        static uint64_t h0; static int calm;
        uint64_t h = 1469598103934665603ULL ^ (uint64_t)phaseSide();
        for (int i = 1; i <= 0xFE; i++) {
            uint8_t* u = unitPtr(i);
            if (!u) continue;
            for (int k = 0xEC; k < 0x3F0; k++) h = (h ^ u[k]) * 1099511628211ULL;
        }
        if (gStepFrames == 1 || h != h0) { h0 = h; calm = 0; } else calm++;
        long need = c.a > 0 ? c.a : 300;
        if (calm >= need) {
            fprintf(stderr, "fe10-bot: settled (frame %d)\n", gFrame);
            next();
        } else if (gStepFrames > (c.b > 0 ? c.b : 20000)) {
            fprintf(stderr, "fe10-bot: settle timeout\n");
            next();
        }
    } else if (c.op == "until") {
        /* until S MASK PERIOD [TIMEOUT]: press MASK every PERIOD frames until side S has lasted
           120 frames without a press */
        if (phaseSide() == c.a) gStable++; else gStable = 0;
        long period = c.c > 0 ? c.c : 120;
        if (gStable >= 120) { next(); return; }
        if (phaseSide() != c.a && gStepFrames % period == 0) press((uint32_t)c.b, 4);
        if (gStepFrames > 40000) { fprintf(stderr, "fe10-bot: until %lld timeout\n", c.a); next(); }
    } else if (c.op == "untilmenu") {
        /* untilmenu MASK PERIOD WORD: press MASK every PERIOD frames until a menu with an entry
           WORD opens (e.g. OK through tutorial dialogs until the first free unit menu) */
        static int serial0, hits;
        std::string word = c.text.substr(c.text.find_last_of(' ') + 1);
        if (gStepFrames == 1) serial0 = gMenuSerial, hits = 0;
        bool hit = false;
        if (gMenuSerial != serial0) {
            serial0 = gMenuSerial;
            for (auto& m : gMenu) if (m == word) hit = true;
            if (hit && ++hits < (c.c > 0 ? c.c : 1)) hit = false;   /* untilmenu MASK PERIOD N WORD: the Nth such menu */
        }
        if (hit) { fprintf(stderr, "fe10-bot: menu %s open (frame %d)\n", word.c_str(), gFrame); next(); return; }
        if (gStepFrames % (c.b > 0 ? c.b : 120) == 0) press((uint32_t)c.a, 4);
        if (gStepFrames > 80000) { fprintf(stderr, "fe10-bot: untilmenu timeout\n"); next(); }
    } else if (c.op == "need") {   /* need U [PERIOD]: OK every PERIOD frames (150) until unit U is on the map (tutorial demos swap the unit table) */
        uint8_t* u = 0;
        static int pf;   /* frames in the player phase only: a slow enemy phase is no timeout */
        if (gStepFrames == 1) pf = 0;
        if (c.a == 0 || (unsigned long)c.a >= 0x80000000ul) {   /* need PERSON: by person record address (dump); need 0: any deployed player unit (Part 2+ armies) */
            /* 0x80000 marks units on the battle preparations screen, but chapters without one (Part 2) keep it
               on the map until the unit acts: accept it after a while (prepCheck has pressed Fight by then) */
            /* on the map a unit has 0x400 (2-4 preparations show the units with flags 0) */
            uint32_t skip = pf > 2400 ? 0x4010 : 0x84010, want = pf > 2400 ? 0x80400 : 0x400;   /* any of want */
            for (int i = 1; i <= 0xFE && !u; i++) {
                uint8_t* v = unitPtr(i);
                if (v && *(uint32_t*)(v + 0xEC) && (c.a == 0 || *(uint32_t*)(v + 0xEC) == (uint32_t)c.a) && unitSide(v) == 0 && !(*(uint32_t*)(v + 0x10C) & skip) && (*(uint32_t*)(v + 0x10C) & want) && (v[0x102] || v[0x103])) u = v;   /* deployed */
            }
        } else u = unitPtr((int)c.a);
        if (prepCheck()) { gStable = 0; return; }   /* preparations first: their units look deployed */
        if (u && *(uint32_t*)(u + 0xEC) && phaseSide() == 0) { gStable++; } else gStable = 0;
        /* a unit without 0x400 (fallback match) may still stand on the battle preparations
           screen, whose menu can open a few hundred frames later: wait longer for it */
        if (gStable >= ((u && !(*(uint32_t*)(u + 0x10C) & 0x400)) ? 2400 : 60)) { fprintf(stderr, "fe10-bot: need %#llx met (frame %d) at %d,%d flags %#x\n", c.a, gFrame, (int8_t)u[0x102], (int8_t)u[0x103], *(uint32_t*)(u + 0x10C)); next(); return; }
        if (prepCheck()) return;
        if (c.d == 1) { if (gStepFrames == 1) gMapStart++; gChapterSerial = gMenuSerial; }   /* need U PERIOD TIMEOUT 1: chapter start, the base menu was just left */
        else if (baseJump()) return;
        /* an OK that lands as the map becomes playable selects the unit under the cursor: its unit menu
           (and OK again, its item lists) hides the unit from the test above, and the OKs went on forever.
           A unit menu in the player phase means the map is playable: back out and press no more OK */
        static int needMenu; static bool onMap;
        if (gStepFrames == 1) needMenu = gMenuSerial, onMap = false;
        if (phaseSide() == 0 && gMenuSerial != needMenu) {
            needMenu = gMenuSerial;
            for (auto& m : gMenu)
                if (m == "Wait") {   /* map unit menu; the base Items menu also has Drop */
                    if (!onMap) fprintf(stderr, "fe10-bot: need: unit menu open (frame %d), backing out\n", gFrame);
                    onMap = true; queue(0x200, 4, 30); queue(0x200, 4, 30); queue(0x200, 4, 30); break;
                }
        }
        if (!onMap && gStepFrames % (c.b > 0 ? c.b : 40) == 0) {
            /* every 4th time left first: a Yes/No prompt that starts on No ("Is it OK to save?" after the
               AI-only Part 3 prologue) would otherwise be answered No forever */
            if (gStepFrames > 6000 && (gStepFrames / (c.b > 0 ? c.b : 40)) % 8 == 7) press(0x200, 4);   /* left in a dialog opens the text log: close it */
            else if ((phaseSide() != 0 || gStepFrames > 6000) && ((gStepFrames / (c.b > 0 ? c.b : 40)) % 4 == 3 || gStepFrames > 6000)) { queue(0x8, 6, 40); queue(0x100, 4, 30); }   /* also the clear save after the ending (phase 0) */
            else press(0x100, 4);
        }
        if (phaseSide() == 0) pf++;
        if (gStepFrames % 20000 == 10000) { fprintf(stderr, "fe10-bot: need: still waiting, phase %d, %d player frames\n", phaseSide(), pf); gShotReq = true; }
        if (pf % 6000 == 3000 && phaseSide() == 0 && c.a == 0) { fprintf(stderr, "fe10-bot: need 0: no deployed player unit yet\n"); dump(); gShotReq = true; }
        if (pf > (c.c > 0 ? c.c : 70000)) {
            /* the unit never came back: chapter over (or lost); continue at "label tail" if the script has one */
            fprintf(stderr, "fe10-bot: need %lld timeout\n", c.a);
            size_t t = gPc;
            for (size_t i = gPc + 1; i < gCmds.size(); i++)
                if (gCmds[i].op == "label" && gCmds[i].text == "tail") { t = i; break; }
            if (t != gPc) { fprintf(stderr, "fe10-bot: skipping to the tail\n"); gPc = t; }
            next();
        }
    } else if (c.op == "keep") {   /* keep U: see keepFrame */
        gKeep.insert((int)c.a);
        next();
    } else if (c.op == "guard") {   /* guard 1|0: see guardFrame */
        if (gGuard != (c.a != 0)) fprintf(stderr, "fe10-bot: guard %s\n", c.a ? "on" : "off");
        gGuard = c.a != 0;
        next();
    } else if (c.op == "heal") {   /* heal ARMY: test shortcut, restore every unit of that army to the most hp the bot has seen on it */
        static std::map<uint32_t, int> best;   /* person -> hp */
        int n = 0;
        for (int i = 1; i <= 0xFE; i++) {
            uint8_t* v = unitPtr(i);
            if (!v || !*(uint32_t*)(v + 0xEC) || unitSide(v) != c.a) continue;
            uint32_t who = *(uint32_t*)(v + 0xEC);
            int hp = (int8_t)v[0x114];
            if (hp <= 0) continue;
            int& b = best[who];
            if (hp > b) b = hp;
            int want = std::max(b, (int)c.b);   /* heal ARMY HP: at least HP (above the maximum: survives an enemy phase) */
            if (hp < want) { v[0x114] = (uint8_t)want; n++; }
        }
        if (n) fprintf(stderr, "fe10-bot: heal: %d units of army %lld\n", n, c.a);
        next();
    } else if (c.op == "weaken") {   /* weaken ARMY HP: test shortcut, cap the hp of every unit of that army */
        int n = 0;
        for (int i = 1; i <= 0xFE; i++) {
            uint8_t* v = unitPtr(i);
            if (!v || !*(uint32_t*)(v + 0xEC) || unitSide(v) != c.a || (int8_t)v[0x114] <= c.b) continue;
            v[0x114] = (uint8_t)c.b;
            n++;
        }
        if (n) fprintf(stderr, "fe10-bot: weaken: %d units of army %lld to %lld hp\n", n, c.a, c.b);
        next();
    } else if (c.op == "gone") {
        if (!unitAlive((int)c.a) || (c.b > 0 && gStepFrames >= c.b)) next();
    } else if (c.op == "nextturn") {
        /* nextturn [TIMEOUT]: wait until the turn counter (+0x12) went up and the player phase
           (+0x11 == 0) has lasted 90 frames; OK every 150 frames during other phases (dialogs) */
        if (baseJump() || prepCheck()) return;
        static int startTurn, sawOther;
        int turn = *(uint16_t*)(lbl_803CAB38 + 0x12);
        if (gStepFrames == 1) startTurn = gActTurn >= 0 ? gActTurn : turn, sawOther = 0, gActTurn = -1;   /* the turn may have ended during the acts */
        if (phaseSide() != 0) sawOther = 1;
        else if (sawOther && turn == startTurn && *(uint16_t*)(lbl_803CAB38 + 0x12) != 0) {
            /* the other phases ran and the player phase came back with the same turn: a game over
               reloaded the battle save (c41: Micaiah died). Stop instead of replaying it forever. */
            static int reloads, map;
            if (map != gMapStart) map = gMapStart, reloads = 0;   /* counted per map */
            if (++reloads >= 2) {
                fprintf(stderr, "fe10-bot: game over: turn %d came back after the enemy phase, stopping (frame %d)\n", turn, gFrame);
                fflush(stderr);
                _exit(3);
            }
            sawOther = 0;
        }
        if (turn != startTurn && phaseSide() == 0) gStable++; else gStable = 0;
        if (phaseSide() != 0 && gStepFrames % 40 == 0) {   /* dialogs: OK through them quickly (not skipped) */
            /* a long wait outside the player phase: maybe the "Is it OK to save?" prompt after a
               won map (starts on No): every 4th time left first */
            if (gStepFrames > 6000 && (gStepFrames / 40) % 8 == 7) press(0x200, 4);   /* left in a dialog opens the text log: close it */
            else if (gStepFrames > 6000 && (gStepFrames / 40) % 4 == 3) { queue(0x8, 6, 40); queue(0x100, 4, 30); }
            else press(0x100, 4);
        }
        if (gStepFrames % 20000 == 10000) { fprintf(stderr, "fe10-bot: nextturn: still waiting, phase %d turn %d\n", phaseSide(), (int)*(uint16_t*)(lbl_803CAB38 + 0x12)); gShotReq = true; }   /* a hang shows up in the shots */
        if (phaseSide() == 0 && turn == startTurn && gStepFrames % 3000 == 2999) {
            /* still the same player phase: end the turn again through the map menu (End is its last entry) */
            fprintf(stderr, "fe10-bot: nextturn: ending the turn again (frame %d)\n", gFrame);
            queue(0x200, 4, 40); queue(0x200, 4, 40); queue(0x800, 4, 90);
            queue(0xFFFFFFFAu, 0, 5);   /* to End from the live cursor */
            queue(0x100, 4, 90); queue(0x100, 4, 60);
        }
        if (gStable >= 90) {
            fprintf(stderr, "fe10-bot: turn %d (frame %d)\n", turn, gFrame);
            next();
        } else if (gStepFrames > (c.a > 0 ? c.a : 20000)) {
            fprintf(stderr, "fe10-bot: nextturn timeout (turn %d phase %d)\n", turn, phaseSide());
            next();
        }
    } else if (c.op == "phase") {
        /* phase S [TIMEOUT]: from the player phase, end the turn through the map menu, then wait
           until phase side S starts (OK every 150 frames meanwhile, as nextturn); for oracle dumps
           at the start of the enemy (1) or other (2) phase */
        if (gStepFrames == 1 && phaseSide() == 0 && c.a != 0) {
            queue(0x200, 4, 40); queue(0x200, 4, 40); queue(0x800, 4, 90);
            queue(0xFFFFFFFAu, 0, 5);   /* to End from the live cursor */
            queue(0x100, 4, 90); queue(0x100, 4, 60);
        }
        if (phaseSide() == c.a && gStepFrames > 400) {
            fprintf(stderr, "fe10-bot: phase %lld (frame %d)\n", c.a, gFrame);
            next();
        } else {
            if (phaseSide() != 0 && gStepFrames % 40 == 0) {   /* dialogs: OK through them quickly (not skipped) */
            /* a long wait outside the player phase: maybe the "Is it OK to save?" prompt after a
               won map (starts on No): every 4th time left first */
            if (gStepFrames > 6000 && (gStepFrames / 40) % 8 == 7) press(0x200, 4);   /* left in a dialog opens the text log: close it */
            else if (gStepFrames > 6000 && (gStepFrames / 40) % 4 == 3) { queue(0x8, 6, 40); queue(0x100, 4, 30); }
            else press(0x100, 4);
        }
        if (gStepFrames % 20000 == 10000) { fprintf(stderr, "fe10-bot: nextturn: still waiting, phase %d turn %d\n", phaseSide(), (int)*(uint16_t*)(lbl_803CAB38 + 0x12)); gShotReq = true; }   /* a hang shows up in the shots */
            if (gStepFrames > (c.b > 0 ? c.b : 20000)) {
                fprintf(stderr, "fe10-bot: phase %lld timeout (phase %d)\n", c.a, phaseSide());
                next();
            }
        }
    } else if (c.op == "costs") {   /* costs X Y R: the map's move-cost grid around X,Y */
        for (long y = c.b - c.c; y <= c.b + c.c; y++) {
            fprintf(stderr, "fe10-bot: costs y=%2ld:", y);
            for (long x = c.a - c.c; x <= c.a + c.c; x++) {
                if (x < 0 || y < 0) { fprintf(stderr, "      "); continue; }
                fprintf(stderr, " %5d", *(int16_t*)(lbl_803EC898 + (getenv("FE10_BOT_LAYER") ? strtol(getenv("FE10_BOT_LAYER"), 0, 0) : 0xd18e) + 2 * (x + y * 64)));
            }
            fprintf(stderr, " |");
            for (long x = c.a - c.c; x <= c.a + c.c; x++) {
                if (x < 0 || y < 0) { fprintf(stderr, "   "); continue; }
                fprintf(stderr, " %02x", lbl_803EC898[0x300d + x + y * 64]);
            }
            fprintf(stderr, "\n");
        }
        next();
    } else if (c.op == "clrflag") {   /* clrflag U MASK: unit flags word +0x10C &= ~MASK (experiments) */
        if (uint8_t* u = unitPtr((int)c.a)) *(uint32_t*)(u + 0x10C) &= ~(uint32_t)c.b;
        next();
    } else if (c.op == "ready") {   /* ready [TIMEOUT]: until the map cursor answers the d-pad (player control):
                                       every 90 frames nudge +x (or -x at the right edge) and compare; if it
                                       did not move, OK (advances event text and prompts) */
        static int sx, sy, phase, at;
        long timeout = c.a ? c.a : 60000;
        if (gStepFrames == 1) phase = 0, at = 0;
        if (gStepFrames > timeout) { fprintf(stderr, "fe10-bot: ready timeout\n"); next(); return; }
        if (gStepFrames < at) return;
        int x, y;
        cursorPos(x, y);
        if (phase == 0) {
            if (phaseSide() != 0) { press(0x100, 4); at = gStepFrames + 90; return; }
            sx = x, sy = y;
            press(x > 0 ? 0x8 : 0x4, 4);   /* -x, or +x at the left edge */
            phase = 1;
            at = gStepFrames + 45;
            return;
        }
        if (x != sx || y != sy) {
            press(sx > 0 ? 0x4 : 0x8, 4);   /* back */
            fprintf(stderr, "fe10-bot: ready: map control at frame %d (cursor %d,%d)\n", gFrame, sx, sy);
            at = 1 << 30;
            gWait = 30;
            next();
            return;
        }
        press(0x100, 4);
        phase = 0;
        at = gStepFrames + 90;
    } else if (c.op == "tutno") {   /* tutno 1|0: answer every Yes/No prompt with No (1-1 tutorial offers) */
        gTutNo = c.a != 0;
        next();
    } else if (c.op == "setflag") {   /* setflag NAME: test shortcut, the script command set("NAME") (gf_complete wins the map) */
        fprintf(stderr, "fe10-bot: setflag %s (frame %d)\n", c.text.c_str(), gFrame);
        scriptSet(c.text.c_str());
        next();
    } else if (c.op == "bgm") {   /* bgm LABEL: test shortcut, play LABEL as the map music (pool A slot 0), as an event BGM change */
        char* w = (char*)fe10_alloc(c.text.size() + 1, 4);   /* 32-bit addressable copy */
        memcpy(w, c.text.c_str(), c.text.size() + 1);
        fprintf(stderr, "fe10-bot: bgm %s -> %d (frame %d)\n", w, soundBgmStartInSlot(0, w, 500.0f), gFrame);
        next();
    } else if (c.op == "winafter") {   /* winafter N: test shortcut, set gf_complete once the map's turn counter reached N */
        /* by turns played on this map: the endgame keeps counting the turn across its maps (it
           started at 16 there, and a flag set before the first turn passes did not end the map) */
        int turn = *(uint16_t*)(lbl_803CAB38 + 0x12);
        static int base = -1, last = -1, serial = -1;
        if (base < 0 || turn < last || gMapStart != serial) base = turn, serial = gMapStart;
        last = turn;
        int played = turn - base + 1;
        if (played >= c.a) { fprintf(stderr, "fe10-bot: winafter %lld: turn %d (%d on this map), setflag gf_complete\n", c.a, turn, played); scriptSet("gf_complete"); }
        next();
    } else if (c.op == "weatherfade") {
        const bool ok = c.a >= 0 && c.a <= 255 && c.b >= 0 && c.b <= 255 && c.c >= 17 && c.c <= 60000 &&
                        scriptSetWeatherAlpha(int(c.a), int(c.b), int(c.c));
        fprintf(stderr, "fe10-bot: weatherfade %lld %lld %lld %s\n", c.a, c.b, c.c, ok ? "applied" : "unavailable");
        next();
    } else if (c.op == "weather") {
        const bool ok = c.a >= 0 && c.a <= 21 && scriptSetWeather(static_cast<uint8_t>(c.a));
        fprintf(stderr, "fe10-bot: weather %lld %s\n", c.a, ok ? "applied" : "unavailable");
        next();
    } else if (c.op == "blinkpin") {
        fe10_blink_pin = c.a != 0;
        next();
    } else if (c.op == "rnglow") {
        fe10_rng_force = (int)c.a;
        next();
    } else if (c.op == "stirset") {
        randSeedSet(static_cast<int32_t>(c.a));
        next();
    } else if (c.op == "stirlog") {
        fprintf(stderr, "fe10-bot: stir tick %d state %08x\n", gameTimeCounterGet(), unsigned(lbl_804CB5D8));
        next();
    } else if (c.op == "rngset") {   /* rngset A B C: the game RNG state lbl_804CB5D0 (3 x u16, oracle runs) */
        lbl_804CB5D0[0] = (uint16_t)c.a;
        lbl_804CB5D0[1] = (uint16_t)c.b;
        lbl_804CB5D0[2] = (uint16_t)c.c;
        next();
    } else if (c.op == "poke") {   /* poke U OFF VAL: one byte of the unit record */
        if (uint8_t* u = unitPtr((int)c.a)) if (c.b >= 0 && c.b < 0x3F0) u[c.b] = (uint8_t)c.c;
        next();
    } else if (c.op == "peek") {   /* peek U OFF LEN: bytes of the unit record */
        fprintf(stderr, "fe10-bot: peek %d %#lx:", (int)c.a, (long)c.b);
        if (uint8_t* u = unitPtr((int)c.a)) for (long i = c.b; i >= 0 && i < c.b + c.c && i < 0x3F0; i++) fprintf(stderr, " %02x", u[i]);
        fprintf(stderr, " (frame %d)\n", gFrame);
        next();
    } else if (c.op == "setexp") {   /* setexp U EXP: exp byte +0xFF (level +0xFE) */
        if (uint8_t* u = unitPtr((int)c.a)) u[0xFF] = (uint8_t)c.b;
        next();
    } else if (c.op == "sethp") {   /* sethp U HP: current hp byte +0x114 (test setups: wounded units for staves) */
        if (uint8_t* u = unitPtr((int)c.a)) u[0x114] = (uint8_t)c.b;
        next();
    } else if (c.op == "mem") {   /* mem OFF LEN: bytes of lbl_803CAB38 */
        fprintf(stderr, "fe10-bot: mem %#llx:", c.a);
        for (long i = 0; i < c.b; i++) fprintf(stderr, "%s%02x", i % 16 ? "" : " ", lbl_803CAB38[c.a + i]);
        fprintf(stderr, "\n");
        next();
    } else if (c.op == "pokegd") {   /* pokegd OFF VAL: one byte of lbl_803CAB38 (+0x12 = turn, low byte: wins by turns) */
        lbl_803CAB38[c.a] = (uint8_t)c.b;
        next();
    } else if (c.op == "grid") {   /* grid OFF SIZE X0 Y0: 14x10 tiles of a Map layer (lbl_803EC898+OFF, SIZE 1 or 2 bytes) */
        for (long y = c.d; y < c.d + 10; y++) {
            fprintf(stderr, "fe10-bot: grid %#llx y=%2ld:", c.a, y);
            for (long x = c.c; x < c.c + 14; x++) {
                long i = x + y * 64;
                int v = c.b == 2 ? *(int16_t*)(lbl_803EC898 + c.a + 2 * i) : lbl_803EC898[c.a + i];
                fprintf(stderr, " %4x", v & 0xffff);
            }
            fprintf(stderr, "\n");
        }
        next();
    } else if (c.op == "basemenu") {
        /* basemenu: get to the plain base camp menu. Cancel skips base conversations and popups; on the
           plain menu it opens the "on to the next chapter?" Yes/No prompt, which a second cancel closes. */
        static int serial0, closeAt;
        if (gStepFrames == 1) serial0 = gMenuSerial, closeAt = 0;
        if (closeAt) {
            if (gStepFrames == closeAt) press(0x200, 4);
            if (gStepFrames >= closeAt + 120) { fprintf(stderr, "fe10-bot: base menu ready (frame %d)\n", gFrame); next(); }
            return;
        }
        bool yn = false;
        for (auto& m : gMenu) if (m == "No") yn = true;
        if (yn && gMenuSerial != serial0) {
            if (c.a == 1) { fprintf(stderr, "fe10-bot: next-chapter prompt open (frame %d)\n", gFrame); next(); return; }   /* basemenu 1: leave the prompt open */
            closeAt = gStepFrames + 60;
            return;
        }
        if (gStepFrames % 200 == 0) press(0x200, 4);
        if (gStepFrames > 30000) { fprintf(stderr, "fe10-bot: basemenu timeout\n"); next(); }
    } else if (c.op == "pick") {
        /* pick [MASK] WORD: press MASK (opens the menu), wait up to 300 frames for a newly opened menu with
           an entry WORD, move down to it and press OK */
        static int idx, at, serial0, fx, fy, pressed;
        std::string word = c.a ? c.text.substr(c.text.find(' ') + 1) : c.text;   /* may contain spaces (Battle Save) */
        if (c.a == 0x800 && word == "End" && gActTurn >= 0 && gQueue.empty()
            && (phaseSide() != 0 || *(uint16_t*)(lbl_803CAB38 + 0x12) != gActTurn)) {
            /* the turn ended by itself after the last unit acted: do not wait for the next player phase
               and end that one too (it would run without `heal` and without moves) */
            fprintf(stderr, "fe10-bot: pick End: turn %d already ended (frame %d)\n", gActTurn, gFrame);
            next();
            return;
        }
        if (gStepFrames == 1) {
            idx = -1, at = 0, serial0 = gMenuSerial, pressed = 0, fx = -1;
            /* the map menu opens on an empty tile only: on a unit (Part 2 maps start with the cursor on one)
               the same button selects it; step to a free neighbour first */
            int cx, cy;
            cursorPos(cx, cy);
            if (c.a == 0x800 && occupied(cx, cy)) {
                static const int d[8][2] = {{1,0},{-1,0},{0,1},{0,-1},{1,1},{-1,1},{1,-1},{-1,-1}};
                for (int k = 0; k < 8 && fx < 0; k++)
                    if (cx + d[k][0] >= 0 && cy + d[k][1] >= 0 && !occupied(cx + d[k][0], cy + d[k][1])) fx = cx + d[k][0], fy = cy + d[k][1];
            }
        }
        if (!pressed) {
            if (fx >= 0 && gStepFrames < 200 && !cursorStep(fx, fy, true)) return;
            pressed = 1;
            serial0 = gMenuSerial;
            at = gStepFrames;
            if (c.a) press((uint32_t)c.a, 4);
            return;
        }
        if (idx < 0) {
            if (gMenuSerial != serial0 || !c.a)
                for (size_t k = 0; k < gMenu.size(); k++) if (gMenu[k] == word) idx = (int)k;
            if (idx < 0) {
                if (gMenuSerial != serial0 && word == "Battle Save" && !gMenu.empty() && gMenu.back() == "End") {
                    /* the map menu is open and has no such entry: Hard mode has no Battle Save */
                    fprintf(stderr, "fe10-bot: pick Battle Save: the map menu has none (Hard mode)\n");
                    queue(0x200, 4, 60);
                    next();
                    while (gPc < gCmds.size() && (gCmds[gPc].op == "press" || gCmds[gPc].op == "wait" || gCmds[gPc].op == "shot")) gPc++;   /* the prompt's answers */
                    return;
                }
                if (gStepFrames > at + 300) {
                    /* an animation or a unit menu was in the way: close it and try again a few times */
                    static size_t retryPc = (size_t)-1; static int retries;
                    if (retryPc != gPc) retryPc = gPc, retries = 0;
                    fprintf(stderr, "fe10-bot: pick %s: not in the menu%s\n", word.c_str(), retries < 4 ? ", again" : "");
                    if (retries++ < 4) { queue(0xFFFFFFFCu, 0, 2); queue(0x200, 4, 60); queue(0x200, 4, 60); queue(0, 0, 400); gStepFrames = 0; }
                    else { retryPc = (size_t)-1; next(); }
                }
                return;
            }
            gPickIdx = idx;
            queue(0, 0, 20);              /* let the menu settle: it sets its remembered cursor after opening */
            queue(0xFFFFFFF9u, 0, 5);     /* downs from the live cursor, counted when the queue gets here */
            queue(0x100, 4, 60);
            at = gStepFrames;
            return;
        }
        if (gStepFrames > at + 2) next();
    } else if (c.op == "basepick") {   /* basepick WORD: on the base camp menu (open under closed prompts) move to WORD and OK */
        int idx = -1, n = (int)gBaseMenu.size();
        for (int k = 0; k < n; k++) if (gBaseMenu[k] == c.text) idx = k;
        if (idx < 0 || !gBaseCur) { fprintf(stderr, "fe10-bot: basepick %s: no base menu\n", c.text.c_str()); next(); return; }
        int cur = *gBaseCur;
        if (cur < 0 || cur >= n) cur = 0;
        int dn = ((idx - cur) % n + n) % n;
        fprintf(stderr, "fe10-bot: basepick %s: cursor %d, %d down\n", c.text.c_str(), cur, dn);
        for (int k = 0; k < dn; k++) queue(0x1, 4, 40);
        queue(0x100, 4, 60);
        next();
    } else if (c.op == "label") {   /* label NAME: jump target */
        next();
    } else if (c.op == "endblock") {
        next();
    } else if (c.op == "dump") {
        dump();
        next();
    } else if (c.op == "drawn") {   /* drawn 1|0: see drawnFrame */
        gDrawn = c.a != 0;
        next();
    } else if (c.op == "rewind") {   /* rewind STEPS [TIMEOUT]: once the rewind is ready, go back STEPS snapshots */
        if (fe10_rewind_ready() && fe10_rewind_count() > c.a) {
            int to = fe10_rewind_count() - 1 - (int)c.a;
            fprintf(stderr, "fe10-bot: rewind %lld -> %d: %s\n", c.a, to, fe10_rewind_restore(to) ? "ok" : "refused");
            next();
        } else if (gStepFrames > (c.b > 0 ? c.b : 3000)) {
            fprintf(stderr, "fe10-bot: rewind timeout (ready %d, %d snapshots)\n", fe10_rewind_ready(), fe10_rewind_count());
            next();
        }
    } else if (c.op == "door" || c.op == "instdoor" || c.op == "chest") {
        /* door|instdoor|chest X Y: test setups for map scenery, the script commands DoorOpen /
           InstantDoorOpen / TBoxOpen (rK scriptDoorOpen / scriptInstantDoorOpen / scriptTBoxOpen) */
        int r = c.op == "door" ? scriptDoorOpen((int)c.a, (int)c.b) : c.op == "instdoor" ? scriptInstantDoorOpen((int)c.a, (int)c.b) : scriptTBoxOpen((int)c.a, (int)c.b);
        fprintf(stderr, "fe10-bot: %s %lld,%lld -> %d\n", c.op.c_str(), c.a, c.b, r);
        next();
    } else if (c.op == "rewindopen") {   /* rewindopen: as the rewind button (opens the overlay) */
        fe10_rewind_request();
        next();
    } else if (c.op == "restartopen") {   /* restartopen: as the map menu entry Restart (opens the window) */
        fe10_restart_request();
        next();
    } else if (c.op == "restart") {   /* restart POINT [TIMEOUT] */
        if (fe10_restart_ready()) {
            fprintf(stderr, "fe10-bot: restart %lld: %s (frame %d)\n", c.a, fe10_restart_go((int)c.a) ? "ok" : "refused", gFrame);
            next();
        } else if (gStepFrames > (c.b > 0 ? c.b : 6000)) {
            fprintf(stderr, "fe10-bot: restart timeout (frame %d)\n", gFrame);
            next();
        }
    } else if (c.op == "procs") {   /* procs LABEL: print the process trees and heaps (leave.cpp) */
        fe10_leave_dump(c.text.c_str());
        next();
    } else if (c.op == "waitproc") {   /* waitproc SCRIPT [MASK] [TIMEOUT]: until a process of this script runs; MASK every 60 frames */
        const bool there = fe10_proc_running((uint32_t)c.a);
        if (there || gStepFrames > (c.c > 0 ? c.c : 6000)) {
            fprintf(stderr, "fe10-bot: process %08llx %s after %d frames (frame %d)\n", c.a, there ? "runs" : "did not come", gStepFrames, gFrame);
            next();
        } else if (c.b && gStepFrames % 60 == 0) press((uint32_t)c.b, 4);
    } else if (c.op == "key") {   /* key NAME: like a real key or button (input.cpp), also in the port's windows */
        if (gStepFrames == 1) {
            fprintf(stderr, "fe10-bot: key %s (frame %d)\n", c.text.c_str(), gFrame);
            fe10_input_sim_key(c.text.c_str(), 6);
        }
        if (gStepFrames >= 30) next();
    } else if (c.op == "cpsave") {   /* cpsave [TIMEOUT]: save a checkpoint at the next free cursor */
        if (fe10_checkpoint_ready()) {
            const int i = fe10_checkpoint_save(-1);
            fprintf(stderr, "fe10-bot: checkpoint save -> %d: %s (frame %d)\n", i, i < 0 ? "failed" : fe10_checkpoint_label(fe10_checkpoints()[i]).c_str(), gFrame);
            next();
        } else if (gStepFrames > (c.a > 0 ? c.a : 6000)) {
            fprintf(stderr, "fe10-bot: checkpoint save timeout (frame %d)\n", gFrame);
            next();
        }
    } else if (c.op == "cpload") {   /* cpload N [TIMEOUT]: load the N-th checkpoint (0 = newest) as soon as possible */
        if (fe10_checkpoint_can_load()) {
            fprintf(stderr, "fe10-bot: checkpoint load %lld: %s (frame %d)\n", c.a, fe10_checkpoint_load((int)c.a) ? "ok" : "refused", gFrame);
            next();
        } else if (gStepFrames > (c.b > 0 ? c.b : 6000)) {
            fprintf(stderr, "fe10-bot: checkpoint load timeout (frame %d)\n", gFrame);
            next();
        }
    } else if (c.op == "cpwait") {   /* cpwait [TIMEOUT]: until the loaded checkpoint is on the map */
        if (!fe10_checkpoint_loading()) {
            fprintf(stderr, "fe10-bot: checkpoint is back after %d frames (frame %d)\n", gStepFrames, gFrame);
            next();
        } else if (gStepFrames > (c.a > 0 ? c.a : 6000)) {
            fprintf(stderr, "fe10-bot: checkpoint wait timeout (frame %d)\n", gFrame);
            next();
        }
    } else if (c.op == "restartinfo") {
        fprintf(stderr, "fe10-bot: restart ready %d, preparations %d, base %d, chapter start %d (frame %d)\n", fe10_restart_ready(),
                fe10_restart_have(0), fe10_restart_have(1), fe10_restart_have(2), gFrame);
        next();
    } else if (c.op == "rewindinfo") {
        fprintf(stderr, "fe10-bot: rewind ready %d, uses %d/%d, map mode %d, %d snapshots:", fe10_rewind_ready(), fe10_rewind_uses(),
                fe10_rewind_limit(), lbl_804CB830, fe10_rewind_count());
        for (int i = 0; i < fe10_rewind_count(); i++) fprintf(stderr, " [%d] %s;", i, fe10_rewind_label(i));
        fprintf(stderr, "\n");
        next();
    } else if (c.op == "statedump") {   /* statedump PATH [LABEL] */
        std::string path = c.text, label;
        size_t sp = path.find(' ');
        if (sp != std::string::npos) {
            label = path.substr(sp + 1);
            path.resize(sp);
        }
        fe10_statedump(path.c_str(), label.c_str(), gFrame);
        next();
    } else if (c.op == "shotrange") {
        gShotStart = gFrame + 1;
        gShotCount = c.a;
        fprintf(stderr, "fe10-bot: shotrange %d count %d\n", gShotStart, gShotCount);
        next();
    } else if (c.op == "shot") {
        gShotReq = true;
        next();
    } else if (c.op == "lineup") {   /* lineup U FILE: battle-model review test scene (bmlineup.cpp) */
        const char* file = c.text.c_str();
        while (*file && *file != ' ') file++;
        while (*file == ' ') file++;
        if (fe10_lineup_step(lbl_804CB810, unitPtr((int)c.a), file)) { fprintf(stderr, "fe10-bot: lineup done (frame %d)\n", gFrame); next(); }
    } else if (c.op == "bmunit") {   /* bmunit U E KEEP ID PID JID IID SX SY EX EY (bmlineup.cpp) */
        fe10_bmunit(lbl_804CB810, c.text.c_str());
        next();
    } else if (c.op == "film") {   /* film NAME: capture every other frame; film -: stop */
        if (c.text.rfind("gap ", 0) == 0) fe10_film_gap((float)atof(c.text.c_str() + 4));
        else fe10_film(c.text.c_str());
        next();
    } else if (c.op == "log") {
        fprintf(stderr, "fe10-bot: %s (frame %d)\n", c.text.c_str(), gFrame);
        next();
    } else if (c.op == "quit") {
        fprintf(stderr, "fe10-bot: quit at frame %d\n", gFrame);
        fflush(stderr);
        _exit(0);
    } else if (fe10_verify_cmd(c.op.c_str(), c.text.c_str())) {   /* verify.cpp: vtest, tabledump */
        next();
    } else {
        fprintf(stderr, "fe10-bot: unknown command %s\n", c.op.c_str());
        next();
    }
}
} // namespace

extern "C" int fe10_blink_pin = 0;   /* blinkpin: read by portraitMouthUpdate */
extern "C" int fe10_rng_force = 0;   /* read by the game's rnd() (rD fn_80089AA8.cpp) */

extern "C" void fe10_bot_menu_proc(void* proc, int curOff) {
    gMenuCur = (signed char*)proc + curOff; gMenuSerialCur = gMenuSerial;
    for (auto& m : gMenu) if (m == "Library") { gBaseMenu = gMenu; gBaseCur = gMenuCur; }
}
/* downs from the live menu cursor to entry idx (the menus wrap and remember their cursor) */
static int downsTo(int idx) {
    int n = (int)gMenu.size();
    int cur = (gMenuCur && gMenuSerialCur == gMenuSerial) ? *gMenuCur : 0;
    if (cur < 0 || cur >= n) cur = 0;
    return n ? ((idx - cur) % n + n) % n : idx;
}
extern "C" void fe10_bot_menu(const char* const* names, int n) {
    gMenu.clear();
    for (int i = 0; i < n; i++) gMenu.push_back(names[i] ? names[i] : "");
    gMenuSerial++;
    if (gTutNo && gMenu.size() == 2 && gMenu[0] == "Yes" && gMenu[1] == "No") {
        /* "Is it OK to save?" after a chapter is a Yes/No menu too: answered No, the game asks again at once,
           forever. A tutorial offer does not come back: the 4th prompt in a row, each within 5000 frames, gets Yes */
        static int lastFrame = -100000, streak;
        streak = gFrame - lastFrame < 5000 ? streak + 1 : 0;
        lastFrame = gFrame;
        queue(0xFFFFFFFFu & 0, 0, 30);   /* settle */
        queue(streak >= 3 ? 0x8 : 0x4, 4, 30);
        queue(0x100, 4, 60);
        fprintf(stderr, "fe10-bot: tutno: answered %s (frame %d)\n", streak >= 3 ? "Yes (the prompt keeps coming back)" : "No", gFrame);
    }
    if (getenv("FE10_BOT")) {
        std::string all;
        for (auto& m : gMenu) all += (all.empty() ? "" : "|") + m;
        fprintf(stderr, "fe10-bot: menu %s\n", all.c_str());
    }
}

/* guard 1: test shortcut for the enemy and allied phases. heal alone does not last there: a battle
   brings hp above the maximum back to it, and Micaiah (17 max hp) died that way in chapter id 7
   (run b9j). Outside the player phase, set the hp gain (+0x119, s8) of the player and allied units to
   +100 (the getter caps at the class maximum, job +0x104) and refill once; back in the player phase,
   put the saved gain back, so saves, vtest and btest see the real stats. Damage is left alone. */
static void keepFrame(void) {
    if (phaseSide() == 0) return;
    for (int i : gKeep) {
        uint8_t* v = unitPtr(i);
        if (v && *(uint32_t*)(v + 0xEC) && unitSide(v) == 0 && (int8_t)v[0x114] > 0 && (int8_t)v[0x114] < 120) v[0x119] = 100, v[0x114] = 120;
    }
}
static void drawnFrame(void) {
    static std::map<int, std::pair<int, int>> last;
    if (!gDrawn) return last.clear();
    for (int i = 1; i <= 0xFE; i++) {
        uint8_t* v = unitPtr(i);
        if (!v || !*(uint32_t*)(v + 0xEC) || unitSide(v) < 0 || unitSide(v) > 3) {
            if (last.erase(i)) fprintf(stderr, "fe10-bot: drawn %d gone (frame %d)\n", i, gFrame);
            continue;
        }
        const std::pair<int, int> at((int)floorf(*(float*)(v + 4)), (int)floorf(*(float*)(v + 8)));   /* UnitGetDispX, UnitGetDispY */
        auto it = last.find(i);
        if (it != last.end() && it->second == at) continue;
        last[i] = at;
        fprintf(stderr, "fe10-bot: drawn %d %d %d of %d %d (frame %d)\n", i, at.first, at.second, (int8_t)v[0x102], (int8_t)v[0x103], gFrame);
    }
}
static void guardFrame(void) {
    struct Saved { uint32_t who; uint8_t gain; };
    static std::map<int, Saved> saved;   /* unit index -> person, original hp gain */
    if (!gGuard || phaseSide() == 0) {
        for (auto& [i, sv] : saved) {
            uint8_t* v = unitPtr(i);
            if (v && *(uint32_t*)(v + 0xEC) == sv.who) v[0x119] = sv.gain;
        }
        saved.clear();
        return;
    }
    for (int i = 1; i <= 0xFE; i++) {
        uint8_t* v = unitPtr(i);
        if (!v || !*(uint32_t*)(v + 0xEC) || (int8_t)v[0x114] <= 0) continue;
        int side = unitSide(v);
        if (side != 0 && side != 2) continue;
        auto it = saved.find(i);
        if (it != saved.end() && it->second.who == *(uint32_t*)(v + 0xEC)) continue;
        saved[i] = {*(uint32_t*)(v + 0xEC), v[0x119]};
        v[0x119] = 100;
        const uint32_t jw = *(uint32_t*)(v + 0xF0);
        const uint8_t* job = jw ? (const uint8_t*)fe10_p32(jw) : nullptr;
        if (job) v[0x114] = job[0x104];
    }
}

extern "C" {
/* buttons to OR into channel 0 for this read; `frame` advances once per game frame */
uint32_t fe10_bot_buttons(int frame, uint32_t* trig) {
    fe10_statedump_tick(frame);
    if (!gLoaded) load();
    if (!gActive) return 0;
    if (frame != gFrame) {
        gFrame = frame;
        fe10_lineup_trace(lbl_804CB810, frame);
        if (lbl_804CB810) fe10_film_tick(lbl_804CB810);
        {   /* log every phase change with the turn (allied/other army phases, rewind tests) */
            static int lastSide = -1, lastTurn = -1;
            int side = phaseSide(), turn = lbl_803CAB38[0x12];
            if (side != lastSide || turn != lastTurn) {
                fprintf(stderr, "fe10-bot: phase side %d turn %d (frame %d) chapter %d\n", side, turn, frame, lbl_803CAB38[0x10]);
                lastSide = side, lastTurn = turn;
            }
        }
        guardFrame();
        keepFrame();
        drawnFrame();
        if (gHoldLeft <= 0) step();
    }
    if (gHoldLeft > 0) {
        gHoldLeft--;
        if (!gTrigDone) {
            gTrigDone = true;
            *trig |= gHold;
        }
        return gHold;
    }
    return 0;
}
bool fe10_bot_active(void) {
    if (!gLoaded) load();
    return gActive;
}
bool fe10_bot_in_shot_range(int frame) {
    return frame >= gShotStart && frame - gShotStart < gShotCount;
}
bool fe10_bot_shot_pending(void) { return gShotReq; }
bool fe10_bot_take_shot(void) {
    bool r = gShotReq;
    gShotReq = false;
    return r;
}
}
