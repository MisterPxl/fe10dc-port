#include "game/names.h"
/* Round 20, functionally equal (check_regs.py: sched): procMuBounceUpdate. Self-contained. fn_800FCA40.c with exported bodies removed plus the draft from wip/fn_800FCD10.c. Moved (harmless): the first two float loads (a constant and the field at 0x48) are in the other order. */
#include "game/rE_800E5DE4/mapunit.h"

/* Map-unit effect processes (guessed): small processes that animate one
 * MapUnit (+0x30): colour fades, bobbing, jumps and anim swaps. Each class
 * uses the fields after +0x34 differently. */
typedef union PSlot {
    s32 i;
    u32 u;
    f32 f;
    u16 h;
    GXColor c;
    void* p;
} PSlot;

typedef struct UProc {
    u8 pad0[0x30];
    MapUnit* unit; /* 0x30 */
    PSlot s34;     /* 0x34 */
    PSlot s38;     /* 0x38 */
    PSlot s3C;     /* 0x3C */
    PSlot s40;     /* 0x40 */
    PSlot s44;     /* 0x44 */
    PSlot s48;     /* 0x48 */
    PSlot s4C;     /* 0x4C */
    PSlot s50;     /* 0x50 */
    PSlot s54;     /* 0x54 */
    PSlot s58;     /* 0x58 */
    PSlot s5C;     /* 0x5C */
    PSlot s60;     /* 0x60 */
    u8 pad64[8];
    u8 b6C;        /* 0x6C */
} UProc;

typedef struct CharFlags {
    u8 pad0[0x10];
    u8 flags; /* 0x10 */
} CharFlags;

typedef struct CharDesc {
    u8 pad0[0x10];
    CharFlags* sub; /* 0x10 */
} CharDesc;

typedef struct NameEnt {
    u8 pad0[0xA];
    u8 unkA; /* 0x0A */
} NameEnt;

extern u8 lbl_80367D50[];
extern CharDesc* unitAnimRecordForUnit(MapUnit*);
extern NameEnt* animModeRecordAt(int);
extern int animModeIndexByName(char*);
extern int unitAnimRecordHasSlot(MapUnit*, int);
extern void unitAnimFilesPreload(MapUnit*, int);
extern BOOL unitAnimFilesReady(MapUnit*, int);
extern void unitAnimRecordStart(MapUnit*, s32, s32, s32, s32);
extern void nodeUnblock(void*);
extern double fn_80295940(double);
extern f32 lerpPingPongFloat(f32, f32, int, int);
extern f32 lerpFloat(f32, f32, f32, f32);
extern u32 colourRgbaLerp(GXColor, GXColor, f32);
extern void gActorSetRgb(void*, u8, u8, u8);
extern void unitFigureTintSet(MapUnit*, GXColor);
extern void unitModelSetAlpha(MapUnit*, int);
extern void nodeDestroy(void*);

static inline void SetOff(MapUnit* m, f32 x, f32 y, f32 z) {
    m->offX = x;
    m->offY = y;
    m->offZ = z;
}

static inline void ColorFromU32(GXColor* c, u32 v) {
    c->a = v;
    c->r = v >> 24;
    c->g = v >> 16;
    c->b = v >> 8;
}
void procMuRotateInit(UProc* p, MapUnit* m, u16 f);

BOOL procMuRotateFilesReadyCond(UProc* p);

void procMuRotateWalkAnimStart(UProc* p);

void procMuRotateEnd(UProc* p);

void procUnitQuakeInit(UProc* p);

void procUnitQuakeEnd(UProc* p);

void muFlashSaveColour(UProc* p);

void procMuFlashEnd(UProc* p);

void procUnitTintInit(UProc* p);

void unitFigureTintSetFromRecord(UProc* p);

void procMuBounceInit(UProc* p);

void procMuBounceEnd(UProc* p);

void procPositionTweenInit(UProc* p);

void procPositionTweenEnd(UProc* p);

void procMuTraceInit(UProc* p);

void muTraceDestroy(UProc* p);

void procMuStepInit(UProc* p);

void procMuStepUpdate(UProc* p);

void procMuStepRestart(UProc* p);

void procMuStepEnd(UProc* p);


#pragma use_lmw_stmw off
/* ---- from rE_800E5DE4/wip/fn_800FCD10.c ---- */


void procMuBounceUpdate(UProc* p) {
    f32 t = p->s48.f + 1.0f;
    f32 z;
    p->s48.f = t;
    z = p->unit->z - (p->s40.f - t * (p->s44.f * t));
    if (z > p->s3C.f) {
        z = p->s3C.f;
        p->s48.f = 0.0f;
        p->s40.f = p->s40.f * p->s4C.f;
    }
    p->unit->z = z;
    if (p->s40.f < 0.01f) {
        nodeUnblock(p);
    }
}