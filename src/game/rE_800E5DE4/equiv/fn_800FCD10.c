#include "game/names.h"
/* mapUnitQuakeUpdate: functionally equal (regs, 7 of 32 words differ in registers only). Helpers from fn_800FCA40.c (exported bodies removed), body from wip/fn_800FCD10.c. */
/* symcheck: (a) block 1: float temporaries in other registers, the three stores are equal; leftover f1 at blr of a void function (clean with --ret=none). */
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
#if TARGET_PC
    FE10_P32(void) p;   /* 4-byte slot, as in fn_800FCA40.c */
#else
    void* p;
#endif
} PSlot;

#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
typedef struct UProc {
    u8 pad0[0x30];
    FE10_P32(MapUnit) unit; /* 0x30 */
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
#else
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
#endif

typedef struct CharFlags {
    u8 pad0[0x10];
    u8 flags; /* 0x10 */
} CharFlags;

#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
typedef struct CharDesc {
    u8 pad0[0x10];
    FE10_P32(CharFlags) sub; /* 0x10 */
} CharDesc;
#else
typedef struct CharDesc {
    u8 pad0[0x10];
    CharFlags* sub; /* 0x10 */
} CharDesc;
#endif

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
#if TARGET_PC
extern FE10_PROTO void unitAnimRecordStart(MapUnit*, s32, s32, s32, void *);
#else
extern void unitAnimRecordStart(MapUnit*, s32, s32, s32, s32);
#endif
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


/* ---- from rE_800E5DE4/wip/fn_800FCD10.c ---- */
/* Near misses from the map-unit effect processes in ../fn_800FCA40.c
 * (UProc/PSlot structs and externs live there).
 * mapUnitQuakeUpdate: 6-7 of 32 words, FP register choice only (frsp f1,f1; zero in f2).
 * procMuFlashUpdate / procUnitTintUpdate: the u32 colour is split into stack bytes with the
 *   shift result reused in one register and interleaved stb (a, r, g, b). The
 *   source form is unknown; a GXColor-writing inline gets within 7 of 66 words
 *   for 800FCEE4, and 800FCDD8 still forwards the bytes (size 0xD0 vs 0xE4).
 * procMuBounceUpdate: 17 of 28 words, FP register allocation of the bounce formula. */
void mapUnitQuakeUpdate(UProc* p) {
    f32 s;
    p->s44.f += p->s34.f;
    p->s40.i++;
    s = fn_80295940(p->s44.f);
    SetOff(p->unit, p->s3C.f * s, 0.0f, 0.0f);
    if (p->s40.i >= p->s38.i) {
        nodeUnblock(p);
    }
}