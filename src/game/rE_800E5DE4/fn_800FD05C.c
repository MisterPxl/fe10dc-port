#include "game/names.h"
/* Round 23 (r23b), exact: procMuBounceUpdate. From equiv/fn_800FD05C.c. Shape: the step `p->s48.f += 1.0f` and the
 * unit's z read through small inlines (Tick, Gz, Hgt), and in the clamp the s40 damping store first. */
#include "game/rE_800E5DE4/mapunit.h"

/* Map-unit effect processes (guessed): small processes that animate one
 * MapUnit (+0x30): colour fades, bobbing, jumps and anim swaps. Each class
 * uses the fields after +0x34 differently. */
#if TARGET_PC && defined(__cplusplus)   /* Wii layout: 4-byte slots */
typedef union PSlot {   /* FE10_PROTO: host-only declaration */
    s32 i;
    u32 u;
    f32 f;
    u16 h;
    GXColor c;
    FE10_P32(void) p;
} PSlot;
#else
typedef union PSlot {
    s32 i;
    u32 u;
    f32 f;
    u16 h;
    GXColor c;
    void* p;
} PSlot;
#endif

#if TARGET_PC && defined(__cplusplus)   /* process: Wii layout */
typedef struct UProc {   /* FE10_PROTO: host-only declaration */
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
static_assert(__builtin_offsetof(UProc, b6C) == 0x6C, "UProc");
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


#pragma use_lmw_stmw off
/* ---- from rE_800E5DE4/wip/fn_800FCD10.c ---- */


static inline f32 Hgt(UProc* p, f32 t) { return p->s40.f - t * (p->s44.f * t); }
static inline f32 Tick(UProc* p) { return p->s48.f += 1.0f; }
static inline f32 Gz(UProc* p) { return p->unit->z; }
void procMuBounceUpdate(UProc* p) {
    f32 z;
    z = Tick(p);
    z = Gz(p) - Hgt(p, z);
    if (z > p->s3C.f) {
        p->s40.f = p->s40.f * p->s4C.f;
        z = p->s3C.f;
        p->s48.f = 0.0f;
    }
    p->unit->z = z;
    if (p->s40.f < 0.01f) {
        nodeUnblock(p);
    }
}
