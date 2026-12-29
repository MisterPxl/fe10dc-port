#include "game/names.h"
#include "game/rE_800E5DE4/mapunit.h"
#pragma auto_inline off
#if TARGET_PC && defined(__cplusplus)   /* the slot holds a window address: compare as pointers */
#define FE10_E2NE(...) ((void*)p->e2 != (void*)gActorOwnerClip(m))
#else
#define FE10_E2NE(...) __VA_ARGS__
#endif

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

void procUnitHeadingEaseUpdate(Turn* p) {
    f32 a;
    int k;
    p->t++;
    a = easeInOutCurve(2, p->from, p->to, (f32)p->n, (f32)p->t);
    k = a / 360.0f;
    p->u->angle = 64.0f * (a - 360.0f * (f32)k);
    if (p->t == p->n) {
        p->u->angle = 64.0f * p->target;
        nodeDestroy(p);
    }
}

void procMuThrowUpdate(Hop* p) {
    int a;
    f32 x, y, z;
    p->t++;
    if (p->t >= p->n) {
        p->t = p->n;
        nodeUnblock(p);
    }
    a = easeInOutCurve(2, 0.0f, 255.0f, (f32)p->n, (f32)p->t);
    x = lerpFloat(p->sx, p->ex, (f32)p->n, (f32)p->t);
    y = lerpFloat(p->sy, p->ey, (f32)p->n, (f32)p->t);
    z = lerpFloat(p->sz, p->ez, (f32)p->n, (f32)p->t);
    {
        f32 h = 0.5f * (f32)p->n;
        if ((f32)p->t < h) {
            z += easeOutCurve(2, 0.0f, -0.5f, h, (f32)p->t);
        } else {
            z += easeInCurve(2, -0.5f, 0.0f, h, (f32)p->t - h);
        }
    }
    unitModelSetAlpha(p->u, a);
    {
        MapUnit* u = p->u;
        u->x = x;
        u->y = y;
        u->z = z;
    }
}

#pragma use_lmw_stmw on
static inline void KillFx(Fxp* p) {
    if (p->e) {
        trailProcStop(p->e);
        p->e = 0;
        p->e2 = 0;
    }
}
void procMuTraceUpdate(Fxp* p) {
    void* k;
    int n;
    u8* m = (u8*)p->u + 0x28;
    if (gActorHasEventId(m, 0x50)) {
        u16 f = gActorEventSlotValue(m, 0x50);
        n = 1;
        if (f) n = 3;
        if (p->e) {
            nodeDestroy(p->e);
            p->e = 0;
            p->e2 = 0;
        }
        k = weaponAnimCodeOf(unitWeaponAnimSlot(p->u));
        if (k) {
            u8* m2 = (u8*)p->u + 0x28;
#if TARGET_PC && defined(__cplusplus)
            p->e = trailCreateFromBonePair(m2, (int)(uintptr_t)k, n, procBMapVisualizeFind());
#else
            p->e = trailCreateFromBonePair(m2, k, n, procBMapVisualizeFind());
#endif
            trailColourSet(p->e, p->c);
            *((u8*)p->e + 0x50) |= 0x20;
            p->e2 = (void*)gActorOwnerClip(m2);
        }
    }
    if (gActorHasEventId(m, 0x51)) {
        KillFx(p);
    }
    if (p->e) {
        if (FE10_E2NE((u32)p->e2 != gActorOwnerClip(m))) {
            KillFx(p);
        }
    }
}
#pragma use_lmw_stmw off

void procUnitAwayInit(Knock* p) {
    Mtx34 m;
    int x, y;
    MapUnit* u = p->u;
    p->x = u->x;
    p->y = u->y;
    p->z = u->z;
    p->t = 0;
    {
    Vec v = {0.0f, 1.0f, 0.0f};
    fn_80312654(&m, 0x7A, 0.017453292f * -p->f3C);
    fn_80312DB4(&m, &v, &v);
    {
    f32 a = v.x;
    p->dx = a;
    x = p->x + a;
    }
    {
    f32 b = v.y;
    p->dy = b;
    y = p->y + b;
    }
    }
    if (x < 0 || y < 0 || x >= lbl_803EC898[0] || y >= lbl_803EC898[1]) {
        p->dx *= -1.0f;
        p->dy *= -1.0f;
    }
    p->sx = 0.0f;
    p->sy = 0.0f;
    p->tx = 0.25f * p->dx;
    p->ty = 0.25f * p->dy;
}

static inline int Half(int v) { return v >> 1; }
