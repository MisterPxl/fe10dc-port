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

Proc* fn_80083B84(void* script);              /* find */
void fn_80081A90(Proc* p);                    /* end */
Proc* fn_80081194(void* script, Proc* parent);/* new, the parent waits */
void fn_80083DC4(Proc* p, int label);
void fn_80083B78(Proc* p);                    /* end its loop */
void fn_800CD4A4(int label);                  /* next label of the main process */
void fn_800787E4(void);                       /* pop a heap */
void fn_80079978(void* p);                    /* free */
int fn_800C3974(void);                        /* CmFreeScript: drop the last event script */
void fn_800C3B1C(void);                       /* CmWakeupScripts */
int fn_800A2C44(const char* name);            /* CmbMessUnload */
void fn_800C835C(int kind, int ms);           /* fade: 0 clear, 1 black, 2 from black, 3 to black */
int fn_800C7F90(void);                        /* a fade runs */
int fn_800C7FA0(void);                        /* black */
void fn_800C900C(int kind, int ms);           /* the event scripts' own fader */
void fn_800C3560(void* vm);
void fn_800C3584(void* state);
void fn_800450A4(void* tutorial);
extern uint8_t lbl_803CA870[];
void fn_800CDE60(void);                       /* reset the sound channels */
void fn_800C4348(void);                       /* drop the face loaders */
void fn_80252984(float ms);                   /* fade the music out */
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
Proc* find(uint32_t script) { return fn_80083B84(at<void>(script)); }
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
void resetVm(uint8_t* vm) {   /* as rF fn_801D0B20 leaves it: no call waits */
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
            if (*(const uint32_t*)(f + 0x1C)) fn_800C3974();
            fn_800C3B1C();
            break;
        }
    if (lbl_804CB62C) fn_800A2C44("tut");
}
void endProcesses(Proc* gc) {
    for (int i = 0; i < 0x100; i++) {
        Proc* p = pool(i);
        if (!p->script || (p->flags & 3) || p == gc) continue;
        if (p->parent == 8) {   /* faders */
            p->pause = 0;
            continue;
        }
        if (p->parent >= 10 && at<Proc>(p->parent) != gc) continue;   /* goes with its parent */
        if (p->script == kFace || p->script == kVisualize || p->script == kMapDisp) continue;
        fn_80081A90(p);
    }
    for (int i = 0; i < 0x100; i++)   /* the pause of the menus over the map is counted per process */
        if (pool(i)->script) pool(i)->pause = 0;
    resetVm(lbl_803E5040), resetVm(lbl_803E5064), resetVm(lbl_803E5088);
    fn_800C3560(lbl_803E5040);
    fn_800C3584(nullptr);
    fn_800450A4(lbl_803CA870);
    lbl_803C8DA0[0xA1] = 0;
    lbl_804CB700 = 0;
    lbl_804CB818 = 0;
    fn_800C900C(0, 0);
    fn_800CDE60();
    fn_800C4348();
    endTutorial();
    if (lbl_804CB618) {   /* the way back to the chapter's map is gone with its script; set, no cursor counts as free */
        fn_80079978(lbl_804CB618);
        lbl_804CB618 = nullptr;
    }
    while (lbl_803CD868[3]) fn_800787E4();
}
void giveUp(const char* why) {
    fprintf(stderr, "fe10-checkpoint: could not leave: %s\n", why);
    gImage.clear();
    gRounds = gSkip = gTitle = 0;
    if (gFromTitle) fn_800C835C(0, 0);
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
    if (gFromTitle && find(0x803887F8) && (fn_800C7F90() || !fn_800C7FA0())) fn_800C835C(1, 0);   /* instead of its fade in */
    if (Proc* p = titleScreen()) {   /* as + does (rN fn_8026B96C) */
        ((uint8_t*)p)[0x55] = 1;
        fn_800CD4A4(7);
        ((uint8_t*)p)[0x54] = 1;
        fn_80083DC4(p, 0);
        gFromTitle = true;
    } else if (fileMenuList() && !fn_800C7F90()) {   /* as a loaded save does (rF fn_8019AEA8, state 0x1022) */
        if (!gFromTitle) fn_800C835C(3, kFadeMs);
        gFromTitle = false;
        fn_80252984(kFadeMs);
        fn_800CD4A4(0x1F);
        fn_80083B78(find(0x803887F8));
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
        fn_80252984(kFadeMs);
        fn_800C835C(3, kFadeMs);
    }
    gSkip = skippable() ? gSkip + 1 : 0;
    if (++gRounds < kFadeRounds || (fn_800C7F90() && gRounds < 6 * kFadeRounds)) return;
    if (fn_800C7F90() || !fn_800C7FA0()) fn_800C835C(1, 0);   /* black, whatever the game fades */
    if (gSkip || !chapterHeaps() || lbl_804CB08C || fe10_nand_busy()) {
        if (gRounds < kGiveUp) return;
        fn_800C835C(0, 0);
        return giveUp(gSkip ? "a battle or movie does not end" : "the game is still loading");
    }
    if (trace()) fe10_leave_dump("leaving");
    endProcesses(gc);
    gc->lock = 0;
    gc->loop = 0;
    gc->cur = gc->script + kAfterMap;
    fn_80083DC4(fn_80081194(lbl_80379FA8, gc), 6);
    fn_800CD4A4(0x1F);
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
