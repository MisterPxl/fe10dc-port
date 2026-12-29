#include "game/names.h"
/* Round 20, exact (check_regs.py: exact): procUnitAwayUpdate. Self-contained. check_func.py --strict-references: MATCH. fn_800FC5D8.c with exported bodies removed plus the function (new, written from the asm). Same li; srawi idiom as transformEffectFlashStart: inline with a local constant under #pragma opt_propagation off. */
#include "game/rE_800E5DE4/mapunit.h"
#pragma auto_inline off

/* Map-unit effect processes, part 2 (800FC5D8..800FD65C). */
#if TARGET_PC && defined(__cplusplus)   /* host (C file compiled as C++): Wii layout, 32-bit pointer slots */
typedef struct Turn {   /* FE10_PROTO: host-only declaration */
    u8 pad[0x30];
    FE10_P32(MapUnit) u;  /* 0x30 */
    u8 pad34[4];
    s32 n;       /* 0x38 */
    s32 t;       /* 0x3C */
    u8 pad40[8];
    f32 from;    /* 0x48 */
    f32 to;      /* 0x4C */
    f32 target;  /* 0x50 */
} Turn;
#else
typedef struct Turn {
    u8 pad[0x30];
    MapUnit* u;  /* 0x30 */
    u8 pad34[4];
    s32 n;       /* 0x38 */
    s32 t;       /* 0x3C */
    u8 pad40[8];
    f32 from;    /* 0x48 */
    f32 to;      /* 0x4C */
    f32 target;  /* 0x50 */
} Turn;
#endif

#if TARGET_PC && defined(__cplusplus)   /* host (C file compiled as C++): Wii layout, 32-bit pointer slots */
typedef struct Hop {   /* FE10_PROTO: host-only declaration */
    u8 pad[0x30];
    FE10_P32(MapUnit) u;   /* 0x30 */
    f32 sx, sy, sz; /* 0x34 */
    f32 ex, ey, ez; /* 0x40 */
    u8 pad4C[4];
    s32 t;        /* 0x50 */
    s32 n;        /* 0x54 */
} Hop;
#else
typedef struct Hop {
    u8 pad[0x30];
    MapUnit* u;   /* 0x30 */
    f32 sx, sy, sz; /* 0x34 */
    f32 ex, ey, ez; /* 0x40 */
    u8 pad4C[4];
    s32 t;        /* 0x50 */
    s32 n;        /* 0x54 */
} Hop;
#endif

#if TARGET_PC && defined(__cplusplus)   /* host (C file compiled as C++): Wii layout, 32-bit pointer slots */
typedef struct Fxp {   /* FE10_PROTO: host-only declaration */
    u8 pad[0x30];
    FE10_P32(MapUnit) u;   /* 0x30 */
    GXColor c;    /* 0x34 */
    FE10_P32(void) e;      /* 0x38 */
    FE10_P32(void) e2;     /* 0x3C */
} Fxp;
#else
typedef struct Fxp {
    u8 pad[0x30];
    MapUnit* u;   /* 0x30 */
    GXColor c;    /* 0x34 */
    void* e;      /* 0x38 */
    void* e2;     /* 0x3C */
} Fxp;
#endif

#if TARGET_PC && defined(__cplusplus)   /* host (C file compiled as C++): Wii layout, 32-bit pointer slots */
typedef struct Knock {   /* FE10_PROTO: host-only declaration */
    u8 pad[0x30];
    FE10_P32(MapUnit) u;   /* 0x30 */
    s32 t;        /* 0x34 */
    u8 pad38[4];
    f32 f3C;      /* 0x3C */
    u8 pad40[8];
    f32 x, y, z;  /* 0x48 */
    f32 tx, ty;   /* 0x54 */
    f32 sx, sy;   /* 0x5C */
    f32 dx, dy;   /* 0x64 */
    u8 b6C;       /* 0x6C */
} Knock;
#else
typedef struct Knock {
    u8 pad[0x30];
    MapUnit* u;   /* 0x30 */
    s32 t;        /* 0x34 */
    u8 pad38[4];
    f32 f3C;      /* 0x3C */
    u8 pad40[8];
    f32 x, y, z;  /* 0x48 */
    f32 tx, ty;   /* 0x54 */
    f32 sx, sy;   /* 0x5C */
    f32 dx, dy;   /* 0x64 */
    u8 b6C;       /* 0x6C */
} Knock;
#endif

typedef struct Mtx34 { f32 m[3][4]; } Mtx34;

extern s32 lbl_803EC898[];
extern u8 lbl_8038536C[];
extern void* lbl_80367CA4[];
extern f32 easeInOutCurve(int, f32, f32, f32, f32);
extern f32 lerpFloat(f32, f32, f32, f32);
extern f32 easeOutCurve(int, f32, f32, f32, f32);
extern f32 easeInCurve(int, f32, f32, f32, f32);
extern void nodeDestroy(void*);
extern void nodeUnblock(void*);
extern void unitModelSetAlpha(MapUnit*, int);
extern int gActorHasEventId(void*, int);
extern int gActorEventSlotValue(void*, int);
#if TARGET_PC
extern FE10_PROTO int unitWeaponAnimSlot(MapUnit*);
#else
extern void* unitWeaponAnimSlot(MapUnit*);
#if TARGET_PC && defined(__cplusplus)
#define fn_800F43B0(a0) (fe10_anyptr{unitWeaponAnimSlot(a0)})   /* C file compiled as C++ */
#endif
#endif
#if TARGET_PC
extern FE10_PROTO void* weaponAnimCodeOf(unsigned int);
#else
extern void* weaponAnimCodeOf(void*);
#if TARGET_PC && defined(__cplusplus)
#define fn_800F08DC(a0) (fe10_anyptr{weaponAnimCodeOf(a0)})   /* C file compiled as C++ */
#endif
#endif
#if TARGET_PC
extern FE10_PROTO unsigned char * procBMapVisualizeFind(void);
#else
extern int procBMapVisualizeFind(void);
#endif
#if TARGET_PC
extern FE10_PROTO void* trailCreateFromBonePair(void*, int, int, void *);
#else
extern void* trailCreateFromBonePair(void*, void*, int, int);
#if TARGET_PC && defined(__cplusplus)
#define fn_80179040(a0, a1, a2, a3) (fe10_anyptr{trailCreateFromBonePair(a0, a1, a2, a3)})   /* C file compiled as C++ */
#endif
#endif
extern void trailColourSet(void*, GXColor);
#if TARGET_PC
extern FE10_PROTO void * gActorOwnerClip(void*);
#else
extern int gActorOwnerClip(void*);
#endif
extern void trailProcStop(void*);
extern void fn_80312654(Mtx34*, int, f32);
extern void fn_80312DB4(Mtx34*, Vec*, Vec*);
void procUnitHeadingEaseUpdate(Turn* p);

void procMuThrowUpdate(Hop* p);


#pragma use_lmw_stmw on
static inline void KillFx(Fxp* p) {
    if (p->e) {
        trailProcStop(p->e);
        p->e = 0;
        p->e2 = 0;
    }
}
void procMuTraceUpdate(Fxp* p);

#pragma use_lmw_stmw off

void procUnitAwayInit(Knock* p);


static inline int Half(int v) { return v >> 1; }

/* ---- from build/tmp/r20small/rE/frag_FD65C.c ---- */

#pragma opt_propagation off
static inline int Half12(void) { int x = 0xC; return x >> 1; }
/* Knock-back slide: 12 frames (6 when p->b6C), offset eased from (sx,sy) to (tx,ty). */
void procUnitAwayUpdate(Knock* p) {
    int n = 0xC;
    f32 a;
    f32 b;
    f32* o;
    if (p->b6C) {
        n = Half12();
    }
    if (++p->t >= n) {
        p->t = n;
        nodeUnblock(p);
    }
    a = easeInOutCurve(2, p->sx, p->tx, (f32)n, (f32)p->t);
    b = easeInOutCurve(2, p->sy, p->ty, (f32)n, (f32)p->t);
    o = (f32*)p->u;
    o[4] = a;
    o[5] = b;
    o[6] = 0.0f;
}