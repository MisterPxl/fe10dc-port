#include "game/names.h"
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

#if TARGET_PC   /* character data file (unitAnimRecordForUnit): big-endian 32-bit pointer */
typedef struct CharDesc {   /* FE10_PROTO: host-only declaration */
    u8 pad0[0x10];
    u32 sub; /* 0x10 */
} CharDesc;
#define FE10_SUB(...) ((CharFlags*)fe10_p32(__builtin_bswap32(__VA_ARGS__)))
#else
typedef struct CharDesc {
    u8 pad0[0x10];
    CharFlags* sub; /* 0x10 */
} CharDesc;
#define FE10_SUB(...) __VA_ARGS__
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

void procMuRotateInit(UProc* p, MapUnit* m, u16 f) {
    p->unit = m;
    p->s34.h = f;
    p->s40.i = -1;
    p->s44.i = -1;
    if (f & 1) {
        CharDesc* c = unitAnimRecordForUnit(m);
        if (c) {
            int j = m->unkC7;
            NameEnt* e = animModeRecordAt(j);
            int k;
            if ((FE10_SUB(c->sub)->flags & 8) && e->unkA) {
                k = animModeIndexByName((char*)lbl_80367D50);
            } else {
                k = animModeIndexByName((char*)lbl_80367D50 + 5);
            }
            if (unitAnimRecordHasSlot(m, k)) {
                p->s40.i = j;
                p->s44.i = k;
                unitAnimFilesPreload(m, k);
            }
        }
    }
}

BOOL procMuRotateFilesReadyCond(UProc* p) {
    if (p->s44.i >= 0 && !unitAnimFilesReady(p->unit, p->s44.i)) {
        return 1;
    }
    return 0;
}

void procMuRotateWalkAnimStart(UProc* p) {
    if (p->s40.i != p->s44.i) {
        unitAnimRecordStart(p->unit, p->s44.i, p->s38.i, 0x3A0, 0);
        p->unit->flags |= 0x2000;
    }
}

void procMuRotateEnd(UProc* p) {
    if (p->unit->flags & 0x2000) {
        unitAnimRecordStart(p->unit, p->s40.i, 0x10, 0x20, 0);
    }
}

void procUnitQuakeInit(UProc* p) {
    p->s40.i = 0;
    p->s44.f = 0.0f;
}

void procUnitQuakeEnd(UProc* p) {
    MapUnit* m = p->unit;
    m->offX = 0.0f;
    m->offY = 0.0f;
    m->offZ = 0.0f;
}

void muFlashSaveColour(UProc* p) {
    p->s34.c = p->unit->color;
    p->s44.i = 0;
}

void procMuFlashEnd(UProc* p) {
    gActorSetRgb(p->unit->model, p->s34.c.r, p->s34.c.g, p->s34.c.b);
}

void procUnitTintInit(UProc* p) {
    p->s40.i = 0;
}

void unitFigureTintSetFromRecord(UProc* p) {
    unitFigureTintSet(p->unit, p->s38.c);
}

void procMuBounceInit(UProc* p) {
    MapUnit* m = p->unit;
    p->s34.f = m->x;
    p->s38.f = m->y;
    p->s3C.f = m->z;
    p->s48.f = 0.0f;
}

void procMuBounceEnd(UProc* p) {
    f32 x, y, z;
    MapUnit* m;
    z = p->s3C.f;
    y = p->s38.f;
    x = p->s34.f;
    m = p->unit;
    m->x = x;
    m->y = y;
    m->z = z;
}

void procPositionTweenInit(UProc* p) {
    p->s50.i = 0;
    p->s54.i = 0x10;
    unitModelSetAlpha(p->unit, 0);
}

void procPositionTweenEnd(UProc* p) {
    f32 x, y, z;
    MapUnit* m;
    z = p->s48.f;
    y = p->s44.f;
    x = p->s40.f;
    m = p->unit;
    m->x = x;
    m->y = y;
    m->z = z;
    unitModelSetAlpha(p->unit, 0xFF);
}

void procMuTraceInit(UProc* p) {
    p->s38.i = 0;
    p->s3C.i = 0;
}

void muTraceDestroy(UProc* p) {
    if (p->s38.p) {
        nodeDestroy(p->s38.p);
        p->s38.p = NULL;
        p->s3C.p = NULL;
    }
}

void procMuStepInit(UProc* p) {
    p->s34.i = 0;
}

void procMuStepUpdate(UProc* p) {
    int k = p->s38.i - 12;
    if (p->b6C) {
        k = 0;
    }
    if (++p->s34.i >= k) {
        p->s34.i = 0;
        nodeUnblock(p);
    }
}

void procMuStepRestart(UProc* p) {
    p->s34.i = 0;
    p->s5C.f = p->s54.f;
    p->s60.f = p->s58.f;
    p->s54.f = 0.0f;
    p->s58.f = 0.0f;
}

void procMuStepEnd(UProc* p) {
    MapUnit* m = p->unit;
    m->offX = 0.0f;
    m->offY = 0.0f;
    m->offZ = 0.0f;
}
