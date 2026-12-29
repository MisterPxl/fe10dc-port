#include "game/names.h"
#include "game/rE_800E5DE4/mapunit.h"

/* Map-unit effect processes (guessed): small processes that animate one
 * MapUnit (+0x30): colour fades, bobbing, jumps and anim swaps. Each class
 * uses the fields after +0x34 differently. */
#if TARGET_PC && defined(__cplusplus)   /* Wii layout: 4-byte slots */
typedef union PSlot {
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

#if TARGET_PC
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

#if TARGET_PC
typedef struct CharDesc {
    u8 pad0[0x10];
    FE10_BP32(CharFlags) sub; /* 0x10 */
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

extern "C" {
extern u8 lbl_80367D50[];
extern CharDesc* unitAnimRecordForUnit(MapUnit*);
extern NameEnt* animModeRecordAt(int);
extern int animModeIndexByName(char*);
extern int unitAnimRecordHasSlot(MapUnit*, int);
extern void unitAnimFilesPreload(MapUnit*, int);
extern BOOL unitAnimFilesReady(MapUnit*, int);
#if TARGET_PC
extern FE10_PROTO void unitAnimRecordStart(MapUnit*, s32, s32, s32, p32arg);
#else
extern void unitAnimRecordStart(MapUnit*, s32, s32, s32, s32);
#endif
extern void nodeUnblock(void*);
extern double fn_80295940(double);
extern f32 lerpPingPongFloat(f32, f32, int, int);
extern f32 lerpFloat(f32, f32, f32, f32);
#if TARGET_PC   /* returns the colour packed r<<24|g<<16|b<<8|a (fn_80175E7C_b.cpp) */
extern u32 fe10_lerp_rgba(GXColor, GXColor, f32) FE10_ASM_SYM("fn_80175E7C");
static inline GXColor colourRgbaLerp(GXColor a, GXColor b, f32 t) {
    u32 v = fe10_lerp_rgba(a, b, t);
    GXColor c = {(u8)(v >> 24), (u8)(v >> 16), (u8)(v >> 8), (u8)v};
    return c;
}
#else
extern GXColor colourRgbaLerp(GXColor, GXColor, f32);
#endif
extern void gActorSetRgb(void*, u8, u8, u8);
extern void unitFigureTintSet(MapUnit*, GXColor);
extern void unitModelSetAlpha(MapUnit*, int);
extern void nodeDestroy(void*);

static inline void SetOff(MapUnit* m, f32 x, f32 y, f32 z) {
    m->offX = x;
    m->offY = y;
    m->offZ = z;
}


void procMuFlashUpdate(UProc* p) {
    void* mdl;
    f32 t;
    GXColor c;
    p->s44.i++;
    mdl = p->unit->model;
    if (p->s44.i >= p->s40.i) {
        p->s44.i = p->s40.i;
        nodeUnblock(p);
    }
    t = lerpPingPongFloat(0.0f, 1.0f, p->s40.i, p->s44.i);
    c = colourRgbaLerp(p->s34.c, p->s38.c, t);
    gActorSetRgb(mdl, c.r, c.g, c.b);
}

void procUnitTintUpdate(UProc* p) {
    f32 t;
    p->s40.i++;
    t = lerpFloat(0.0f, 1.0f, p->s3C.i, p->s40.i);
    GXColor c = colourRgbaLerp(p->s34.c, p->s38.c, t);
    unitFigureTintSet(p->unit, c);
    if (p->s40.i >= p->s3C.i) {
        nodeUnblock(p);
    }
}
}
