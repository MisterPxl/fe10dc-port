/* Leave whatever runs for a checkpoint (docs/port/CHECKPOINTS.md "Loading at any time").

   From the free map cursor restart.cpp leaves the map as the game does. Everywhere else in a
   chapter (enemy phase, menus, talks, events, base, preparations, Game Over) the main loop calls
   fe10_leave_tick between two rounds of the processes:
     1. fade to black, at most kGiveUp rounds; a 3D battle or a movie has replaced the map's files
        with its own, so it is skipped with + and 2 until it is over; loading and saving finish
     2. end every process but the main one (GameController), the faders, the face loader and the
        map's display; drop what they held: waiting event scripts, run flags, sound channels, heaps
        on top of the chapter's two
     3. a new E_BMapMain at its label 6, the map's own end; the main process goes on behind the map
        (+0x4E0) with the label after a load, where fe10_restart_dispatch reads the checkpoint
   The title screen and the main list of the file menu are left the way the player leaves them. The
   title always goes through the file menu: there the game reads the save file's common block.

   fe10_leave_dump (bot command "procs"): processes and heaps, for tests. */
#include "fe10/checkpoints.h"
#include "fe10/host.h"

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include "fe10/names.h"

extern "C" {
extern uintptr_t fe10_win;
extern uint8_t lbl_803D9A58[];    /* process pool: 0x100 x 0xB0 */
extern void* lbl_803CD868[16];    /* heaps */
extern uint8_t* lbl_804CB5A8;     /* top heap */
extern int32_t lbl_804CBFF8;      /* depth of the sound group stack */
extern uint32_t lbl_804CB700;
extern uint8_t* lbl_804CB6D4;     /* fader */
extern int16_t lbl_804CB08C;
extern uint8_t* lbl_804CB618;     /* the chapter's map while a scene or tutorial shows another one */
extern void* lbl_804CB62C;        /* a tutorial's script file */
extern uint8_t* lbl_804CB6A0;     /* first event script file; the next one is at +0x1C */
}
extern "C" void fe10_leave_dump(const char* label);
namespace {
struct Proc {   /* rJ, Wii addresses */
    uint32_t script, cur, onEnd, onIdle, loop, name, parent, child, next, prev;
    int16_t sleep;
    uint8_t mark, layer, flags, lock, pause, pad2F;
};
static_assert(sizeof(Proc) == 0x30, "Proc");
Proc* pool(int i) { return (Proc*)(lbl_803D9A58 + i * 0xB0); }
template <class T> T* at(uint32_t a) { return a ? (T*)(fe10_win + a) : nullptr; }
void dumpTree(const Proc* p, int depth) {
    for (; p; p = at<Proc>(p->prev)) {
        const char* n = at<const char>(p->name);
        fprintf(stderr, "fe10-procs: %*s%s %08x+%#x%s fl %02x lock %d layer %d%s%s\n", depth * 2, "", n ? n : "?", p->script, p->cur - p->script,
                p->loop ? " LOOP" : "", p->flags, p->lock, p->layer, p->sleep > 0 ? " sleeping" : "", p->pause ? " paused" : "");
        dumpTree(at<Proc>(p->child), depth + 1);
    }
}
}
extern "C" {
extern Proc* lbl_803E4E60[10];    /* first process of each tree */
extern uint8_t lbl_803E5040[0x24], lbl_803E5064[0x24], lbl_803E5088[0x24];   /* event script machines: script, call, tutorial */
extern uint8_t lbl_803C8DA0[];    /* battle orders of the event scripts */
extern uint8_t lbl_803CAB38[];    /* GameData */
extern int lbl_804CB818;          /* cursor windows hidden, counted */
extern char lbl_80379FA8[], lbl_803832E0[], lbl_80391FD8[], lbl_803887F8[];
extern uint8_t* lbl_804CB934;     /* file menu: +4 state, +0x14 which list */

Proc* procFindByScript(void* script);              /* find */
void nodeDestroy(Proc* p);                    /* end */
void gCameraRenderCommandsClear(void* camera);               /* empties the draw lists; null: of the camera in use */
Proc* spriteCreateActive(void* script, Proc* parent);/* new, the parent waits */
void procScriptGotoState(Proc* p, int label);
void nodeUnblock(Proc* p);                    /* end its loop */
void gameControllerSetWord60(int label);                  /* next label of the main process */
void heapDestroyCurrent(void);                       /* pop a heap */
void heapFreeAligned(void* p);                    /* free */
int scriptCmFreeScript(void);                        /* CmFreeScript: drop the last event script */
void scriptCmWakeupScripts(void);                       /* CmWakeupScripts */
int scriptCmbMessUnload(const char* name);            /* CmbMessUnload */
extern void* lbl_804CB908[2];                 /* the maps of a narration (rF) */
void worldMapDestroy(void* map);                  /* GMapDelete */
void fadeOverlayStartMapped(int kind, int ms);           /* fade: 0 clear, 1 black, 2 from black, 3 to black */
int fadeOverlayIsRunning(void);                        /* a fade runs */
int scriptFadeIsBlackHolding(void);                        /* black */
void forceFadeStart(int kind, int ms);           /* the event scripts' own fader */
void scriptVmSetCurrent(void* vm);
void scriptVmSetStatus(void* state);
void moveSessionInit(void* tutorial);
extern uint8_t lbl_803CA870[];
void soundSilenceAll(void);                       /* reset the sound channels */
void facesReleaseAll(void);                       /* drop the face loaders */
void soundBgmStopAll(float ms);                   /* fade the music out */
int fe10_nand_busy(void);
int fe10_restart_leaving(void);
}
namespace {
constexpr int kFadeMs = 250, kFadeRounds = 20, kGiveUp = 1800, kTitleWait = 1800;
constexpr uint32_t kSkip[] = {0x80382440, 0x803818A8, 0x803818E0, 0x80381A18, 0x80383CC0};   /* battle, movies */
constexpr uint32_t kGc = 0x803832E0, kAfterMap = 0x4E0, kFace = 0x80382918, kVisualize = 0x8037F9D8, kMapDisp = 0x80386148;

std::vector<uint8_t> gImage;   /* waits for the way out */
int gRounds, gSkip, gTitle;
bool gFromTitle;   /* the file menu is only passed through and stays black */

bool trace() {
    static const bool t = getenv("FE10_TRACE_CHECKPOINTS") != nullptr;
    return t;
}
Proc* find(uint32_t script) { return procFindByScript(at<void>(script)); }
bool skippable() {
    for (uint32_t s : kSkip)
        if (find(s)) return true;
    return false;
}
/* a chapter's heaps between its loading and its end: base, map memory, map files, others on top */
bool chapterHeaps() {
    auto named = [](int i, const char* n) { return lbl_803CD868[i] && !strncmp((const char*)lbl_803CD868[i] + 4, n, strlen(n)); };
    return named(0, "Base") && named(1, "BMAP_ME") && named(2, "BMAP_FI");
}
/* also in a battle or movie of the chapter, which put their own files in place of the map's */
bool inChapter() {
    return chapterHeaps() || (skippable() && lbl_803CD868[1] && !strncmp((const char*)lbl_803CD868[1] + 4, "BMAP_ME", 7));
}
void resetVm(uint8_t* vm) {   /* as rF scriptVmStackAlloc leaves it: no call waits */
    memset(vm + 8, 0, 0x10);
    memcpy(vm + 0x18, vm, 4);
    memset(vm + 0x1C, 0, 8);
}
/* A tutorial's script stands behind the chapter's, which sleeps ("cmbS"). The end of the chapter drops
   only the last one, so the chapter's would stay and the list would run in circles once it is loaded
   again. As the game's own TutorialOut and ComebackFunc (Scripts/startup.cmb). Without a script behind
   the sleeping one (the tutorial is just loading or ending) that one must stay. */
void endTutorial() {
    for (const uint8_t* f = lbl_804CB6A0; f; f = at<const uint8_t>(*(const uint32_t*)(f + 0x1C)))
        if (f[3] == 'S') {
            if (*(const uint32_t*)(f + 0x1C)) scriptCmFreeScript();
            scriptCmWakeupScripts();
            break;
        }
    if (lbl_804CB62C) scriptCmbMessUnload("tut");
}
void endProcesses(Proc* gc) {
    for (void*& m : lbl_804CB908)   /* with its process alone the slot would stay, and the next narration would look in it */
        if (m) worldMapDestroy(m);
    for (int i = 0; i < 0x100; i++) {
        Proc* p = pool(i);
        if (!p->script || (p->flags & 3) || p == gc) continue;
        if (p->parent == 8) {   /* faders */
            p->pause = 0;
            continue;
        }
        if (p->parent >= 10 && at<Proc>(p->parent) != gc) continue;   /* goes with its parent */
        if (p->script == kFace || p->script == kVisualize || p->script == kMapDisp) continue;
        nodeDestroy(p);
    }
    for (int i = 0; i < 0x100; i++)   /* the pause of the menus over the map is counted per process */
        if (pool(i)->script) pool(i)->pause = 0;
    resetVm(lbl_803E5040), resetVm(lbl_803E5064), resetVm(lbl_803E5088);
    scriptVmSetCurrent(lbl_803E5040);
    scriptVmSetStatus(nullptr);
    moveSessionInit(lbl_803CA870);
    lbl_803C8DA0[0xA1] = 0;
    lbl_804CB700 = 0;
    lbl_804CB818 = 0;
    forceFadeStart(0, 0);
    soundSilenceAll();
    facesReleaseAll();
    endTutorial();
    if (lbl_804CB618) {   /* the way back to the chapter's map is gone with its script; set, no cursor counts as free */
        heapFreeAligned(lbl_804CB618);
        lbl_804CB618 = nullptr;
    }
    while (lbl_803CD868[3]) heapDestroyCurrent();
}
void giveUp(const char* why) {
    fprintf(stderr, "fe10-checkpoint: could not leave: %s\n", why);
    gImage.clear();
    gRounds = gSkip = gTitle = 0;
    if (gFromTitle) fadeOverlayStartMapped(0, 0);
    gFromTitle = false;
    fe10_checkpoint_failed();
}
bool fileMenuList() {   /* the main list waits for a choice */
    if (!find(0x803887F8) || !lbl_804CB934) return false;
    const uint8_t* g = lbl_804CB934;
    return g[0x14] == 0 && *(const int*)(g + 4) == 0x7E4;
}
Proc* titleScreen() {
    Proc* p = find(0x80391FD8);
    return p && p->cur - p->script >= 0x40 && p->cur - p->script <= 0x48 && !((uint8_t*)p)[0x55] ? p : nullptr;
}
void titleTick() {
    if (gFromTitle && find(0x803887F8) && (fadeOverlayIsRunning() || !scriptFadeIsBlackHolding())) fadeOverlayStartMapped(1, 0);   /* instead of its fade in */
    if (Proc* p = titleScreen()) {   /* as + does (rN titleScreenDraw) */
        ((uint8_t*)p)[0x55] = 1;
        gameControllerSetWord60(7);
        ((uint8_t*)p)[0x54] = 1;
        procScriptGotoState(p, 0);
        gFromTitle = true;
    } else if (fileMenuList() && !fadeOverlayIsRunning()) {   /* as a loaded save does (rF fileMenuUpdate, state 0x1022) */
        if (!gFromTitle) fadeOverlayStartMapped(3, kFadeMs);
        gFromTitle = false;
        soundBgmStopAll(kFadeMs);
        gameControllerSetWord60(0x1F);
        nodeUnblock(find(0x803887F8));
        gTitle = 0;
        fe10_restart_checkpoint(std::move(gImage));
        gImage.clear();
    } else if (++gTitle > kTitleWait) {
        giveUp("the file menu did not come");
    }
}
}  // namespace

extern "C" {
int fe10_leave_possible(void) {
    return gImage.empty() && !fe10_restart_leaving() && find(kGc) && (inChapter() || titleScreen() || fileMenuList());
}
int fe10_proc_running(uint32_t script) { return find(script) != nullptr; }   /* bot command "waitproc" */
int fe10_leave_skipping(void) { return gSkip > 0 && gRounds >= kFadeRounds; }
int fe10_leave_active(void) { return !gImage.empty(); }
/* main loop, before the round of the game's processes */
void fe10_leave_tick(void) {
    if (gImage.empty()) return;
    if (gTitle) return titleTick();
    Proc* gc = find(kGc);
    if (!gc) return;
    if (!gRounds) {
        for (int i = 0; i < 0x100; i++)
            if (pool(i)->script && pool(i)->parent == 8) pool(i)->pause = 0;
        soundBgmStopAll(kFadeMs);
        fadeOverlayStartMapped(3, kFadeMs);
    }
    gSkip = skippable() ? gSkip + 1 : 0;
    if (++gRounds < kFadeRounds || (fadeOverlayIsRunning() && gRounds < 6 * kFadeRounds)) return;
    if (fadeOverlayIsRunning() || !scriptFadeIsBlackHolding()) fadeOverlayStartMapped(1, 0);   /* black, whatever the game fades */
    if (gSkip || !chapterHeaps() || lbl_804CB08C || fe10_nand_busy()) {
        if (gRounds < kGiveUp) return;
        fadeOverlayStartMapped(0, 0);
        return giveUp(gSkip ? "a battle or movie does not end" : "the game is still loading");
    }
    if (trace()) fe10_leave_dump("leaving");
    endProcesses(gc);
    gCameraRenderCommandsClear(nullptr);   /* what they queued to be drawn (a weapon trail) is gone with them */
    gc->lock = 0;
    gc->loop = 0;
    gc->cur = gc->script + kAfterMap;
    procScriptGotoState(spriteCreateActive(lbl_80379FA8, gc), 6);
    gameControllerSetWord60(0x1F);
    if (trace()) fprintf(stderr, "fe10-checkpoint: processes ended after %d rounds\n", gRounds);
    gRounds = 0;
    fe10_restart_checkpoint(std::move(gImage));
    gImage.clear();
}
/* KPADRead: buttons pressed for the player: + and 2 skip a battle or a movie */
uint32_t fe10_leave_buttons(uint32_t* trig) {
    static uint32_t last;
    const uint32_t m = !gSkip ? 0 : gSkip % 20 < 3 ? 0x10 : gSkip % 20 >= 10 && gSkip % 20 < 13 ? 0x100 : 0;
    *trig = m & ~last;
    return last = m;
}
}
void fe10_leave(std::vector<uint8_t> image) {
    gImage = std::move(image);
    gRounds = gSkip = 0;
    gTitle = !inChapter();
}

extern "C" void fe10_leave_dump(const char* label) {
    fprintf(stderr, "fe10-procs: ==== %s: sound depth %d, flags %08x, fader %04x, dvd %d\n", label, lbl_804CBFF8, lbl_804CB700,
            *(uint16_t*)(lbl_804CB6D4 + 0x32), lbl_804CB08C);
    for (int i = 0; i < 16; i++)
        if (uint8_t* h = (uint8_t*)lbl_803CD868[i]) fprintf(stderr, "fe10-procs: heap %d %.11s%s\n", i, (char*)h, h == lbl_804CB5A8 ? " (top)" : "");
    for (int t = 0; t < 10; t++)
        if (lbl_803E4E60[t]) {
            fprintf(stderr, "fe10-procs: tree %d\n", t);
            dumpTree(lbl_803E4E60[t], 1);
        }
}
