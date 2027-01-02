#if TARGET_PC
#include "fe10/effect_replay.h"
#endif
#include "game/names.h"
/* Sword trail ribbon and small process helpers. */
#include "game/rR_80175E5C/types.h"
#if TARGET_PC
#include "fe10/wgpipe.h" /* host: pipe stores go to the GX layer without a store fault */
#endif
#include "game/rR_80175E5C/strpool.h"
#if TARGET_PC
#define F(p, t, o) (*(fe10_field_t<t>*)((u8*)(p) + (o)))   /* pointer fields: 32-bit slots */
#else
#define F(p, t, o) (*(t*)((u8*)(p) + (o)))
#endif

struct Vec { f32 x, y, z; };
struct W3 { u32 a, b, c; };
struct C4 { u8 r, g, b, a; };

struct Seg {
    Vec a;
    Vec b;
    u8 pad[0x28 - 0x18];
};

struct Vtx {
    Vec a;
    Vec b;
    Vec c;
    u8 alpha;
    u8 pad25;
    s16 t;
};

#if TARGET_PC
struct Trail {
    u8 pad0[0x30];
    FE10_P32(void) arch;
    FE10_P32(void) tex;
    u8 c0[4];
    u8 c1[4];
    FE10_P32(Seg) segs;
    FE10_P32(Vtx) verts;
    u16 head;
    u16 x4A;
    u16 count;
    u16 cap;
    u8 flags;
    u8 pad51;
    u8 sub;
    u8 x53;
    u8 x54;
    u8 fade;
    s16 speed;
    char name0[8];
    char name1[8];
};
#else
struct Trail {
    u8 pad0[0x30];
    void* arch;
    void* tex;
    u8 c0[4];
    u8 c1[4];
    Seg* segs;
    Vtx* verts;
    u16 head;
    u16 x4A;
    u16 count;
    u16 cap;
    u8 flags;
    u8 pad51;
    u8 sub;
    u8 x53;
    u8 x54;
    u8 fade;
    s16 speed;
    char name0[8];
    char name1[8];
};
#endif

typedef void (*Fn2)(void*, void*);

extern "C" {
extern u8 lbl_80387BE8[];
void* heapAllocActive(int, const char*, int);
int gSceneCaptureTexturesSize();
void gSceneCaptureBufferReserve(int);
int gActorFindBoneByName(void*, const char*);
Vec gActorBoneWorldPosition(void*, int);
f32 fixedS16ToFloat(int);
void fn_80313484(const Vec*, const Vec*, Vec*);
f32 fn_80313508(const Vec*);
void fn_803134C4(const Vec*, Vec*);
void fn_803134A8(f32, const Vec*, Vec*);
void fn_80313460(const Vec*, const Vec*, Vec*);
void trailSegmentsSpread(Trail*);
void trailRebuild(Trail*);
void sceneCallbackRegister(int, int, void*, void*);
void trailRibbonDraw(Trail*);
void fn_803031CC();
void fn_80302B80(int, int);
void fn_80303200(int, int, int, int, int);
void gfxSetTextureGeneratorCountCached(int);
void gfxSetNumChansCached(int);
void gfxSetChannelControlCached(int, int, int, int, int, int, int);
void gfxSetCombinerStageCountCached(int);
void gfxSetCombinerOrderCached(int, int, int, int);
void gfxSetCombinerOpCached(int, int);
void gfxSetBlendModeCached(int, int, int, int);
void gfxSetCullModeCached(int);
void fn_80304314(int, int, u16);
void gSceneDrawPassSet(int);
void gfxLoadTextureObjectCached(void*, int);
void gfxSetTextureCoordGenCached(int, int, int, int);
void gFogApplyOff();
void* sharedCameraViewMtx();
void fn_80307E48(void*, int);
void gfxSetCurrentMatrixCached(int);
f32 easeOutCurve(f32, f32, f32, f32, int);
void nodeUnblock(void*);
void* procCreate(void*, void*);

void procAutoUpdate(u8* o) {
#if TARGET_PC
    ((Fn2)fe10_p32(F(o, u32, 0x30)))(fe10_p32(F(o, u32, 0x18)), o);
#else
    (*F(o, Fn2, 0x30))(F(o, void*, 0x18), o);
#endif
}

void procDelayDtor(u8* o) {
#if TARGET_PC
    ((Fn2)fe10_p32(F(o, u32, 0x30)))(fe10_p32(F(o, u32, 0x34)), o);
#else
    (*F(o, Fn2, 0x30))(F(o, void*, 0x34), o);
#endif
}

void procTraceStep(Trail* t) {
    t->segs = (Seg*)heapAllocActive(t->cap * 0x28, "", 0);
    t->verts = (Vtx*)heapAllocActive(t->cap * t->sub * 0x28, "", 0);
    if (t->flags & 8) {
        gSceneCaptureBufferReserve(gSceneCaptureTexturesSize());
    }
}

#pragma push
#pragma auto_inline off
void trailSegmentsSpread(Trail* t) {
    if (!(t->flags & 0x10) && 0.0f != fixedS16ToFloat(t->speed)) {
        f32 v = fixedS16ToFloat(t->speed);
        Vec d;
        for (int i = 0; i < t->count; i++) {
            Seg* s = &t->segs[(t->head + i) % t->cap];
            fn_80313484(&s->a, &s->b, &d);
            if (fn_80313508(&d) > 0.0f) {
                fn_803134C4(&d, &d);
                fn_803134A8(v, &d, &d);
                fn_80313460(&s->a, &d, &s->a);
            }
        }
    }
}

#pragma pop
static inline Vec Get(Trail* t, int i) {
    return gActorBoneWorldPosition(t->arch, i);
}

static inline void Push(Trail* t, const Vec& a, Vec b) {
    Seg* p = t->segs;
    Vec lb = b;
    Vec la = a;
    if (p != 0 && !(t->flags & 0x10) && t->fade == 0) {
        Seg* s = &p[(t->head + t->count) % t->cap];
        s->a = la;
        s->b = lb;
        if (t->count == t->cap) {
            t->head = (t->head + 1) % t->cap;
        } else {
            t->count++;
        }
        t->x4A = t->count * t->sub;
    }
}

#if TARGET_PC   /* battle models on the map have no trail nodes: ends of the weapon in hand (rE fn_800F7890.cpp) */
extern "C" int fe10_bm_trail(void* arch, const char* name, float* a, float* b);
static int BmTrail(Trail* t) {
    Vec a, b;
    int k = fe10_bm_trail(t->arch, t->name0, &a.x, &b.x);
    if (k > 0) Push(t, a, b);
    return k >= 0;
}
#endif
void trailRingAppendSegment(Trail* t) {
#if TARGET_PC
    if (BmTrail(t)) return;
#endif
    int a = gActorFindBoneByName(t->arch, t->name0);
    int b = gActorFindBoneByName(t->arch, t->name1);
    if (a < 0 || b < 0) return;
    Vec va = Get(t, a);
    Vec vb = gActorBoneWorldPosition(t->arch, b);
    Push(t, va, vb);
}

typedef void (*GetFn)(Vec*, void*, int);
void procTraceDraw(Trail* t) {
    Vec lb;
    Vec la;
    Vec vb;
    Vec ta;
    Vec bp;
    Vec va;
    if (t->flags & 0x20) {
        trailSegmentsSpread(t);
#if TARGET_PC
        const int own = BmTrail(t);
#else
        const int own = 0;
#endif
        int a = gActorFindBoneByName(t->arch, t->name0);
        int b = gActorFindBoneByName(t->arch, t->name1);
        if (!own && a >= 0 && b >= 0) {
#if TARGET_PC
            /* host: gActorBoneWorldPosition returns the Vec by value (arm64 HFA in s0-s2), not through a
               hidden pointer as on the Wii; the cast call left the trail end points ta/vb as
               uninitialised stack data */
            ta = gActorBoneWorldPosition(t->arch, a);
            *(W3*)&va = *(W3*)&ta;
            vb = gActorBoneWorldPosition(t->arch, b);
#else
            ((GetFn)gActorBoneWorldPosition)(&ta, t->arch, a);
            *(W3*)&va = *(W3*)&ta;
            ((GetFn)gActorBoneWorldPosition)(&vb, t->arch, b);
#endif
            Seg* p = t->segs;
            *(W3*)&bp = *(W3*)&vb;
            *(W3*)&lb = *(W3*)&vb;
            *(W3*)&la = *(W3*)&va;
            if (p != 0 && !(t->flags & 0x10) && t->fade == 0) {
                Seg* s = &p[(t->head + t->count) % t->cap];
                s->a = la;
                s->b = lb;
                if (t->count == t->cap) {
                    t->head = (t->head + 1) % t->cap;
                } else {
                    t->count++;
                }
                t->x4A = t->count * t->sub;
            }
        }
        trailRebuild(t);
        int layer = 3;
        if (t->flags & 8) layer = 4;
        sceneCallbackRegister(layer, 0x97, trailRibbonDraw, t);
    }
}

void procTraceUpdate(Trail* t) {
    int f = t->fade + 1;
    t->fade = f;
    if ((int)(u8)f >= 0x10) {
        t->fade = 0x10;
        nodeUnblock(t);
    }
    int z = 0x10;
    t->c0[3] = easeOutCurve(t->c1[3], 0.0f, z, t->fade, 2);
}

void
#if TARGET_PC
*
#endif
procPointLightSpawn(void* parent) {
    u8* p = (u8*)procCreate(lbl_80387BE8, parent);
    F(p, int, 0x44) = 0;
    F(p, int, 0x4C) = 0;
    F(p, int, 0x48) = 8;
    F(p, f32, 0x40) = 0.0f;
    p[0x54] = 0;
    C4 c = {0xFF, 0xFF, 0xFF, 0xFF};
    Vec v;
    p[0x55] = c.r;
    p[0x56] = c.g;
    p[0x57] = c.b;
    p[0x58] = c.a;
    *(u32*)&v.x = 0;
    *(u32*)&v.y = 0;
    *(u32*)&v.z = 0;
    F(p, Vec, 0x30) = v;
    F(p, int, 0x64) = 0;
    F(p, int, 0x68) = 0;
    F(p, int, 0x6C) = 0;
#if TARGET_PC
    return p;
#endif
}

#if TARGET_PC
#define FIFOF fe10_wgpipe.f32
#else
#define FIFOF (*(volatile f32*)0xCC008000)
#endif
#if TARGET_PC
#define FIFOB fe10_wgpipe.u8
#else
#define FIFOB (*(volatile u8*)0xCC008000)
#endif
static inline void Pos(f32 x, f32 y, f32 z) {
    FIFOF = x;
    FIFOF = y;
    FIFOF = z;
}
static inline void Col(u8 r, u8 g, u8 b, u8 a) {
    FIFOB = r;
    FIFOB = g;
    FIFOB = b;
    FIFOB = a;
}
static inline void Tc(f32 s, f32 tt) {
    FIFOF = s;
    FIFOF = tt;
}

void trailRibbonDraw(Trail* t) {
    u8 obj[0x20];
    if (t->count < 2) return;
    gFogApplyOff();
    fn_803031CC();
    fn_80302B80(9, 1);
    fn_80302B80(0xB, 1);
    fn_80303200(0, 9, 1, 4, 0);
    fn_80303200(0, 0xB, 1, 5, 0);
    if (t->flags & 1) {
        gfxSetBlendModeCached(1, 4, 1, 0);
    } else {
        gfxSetBlendModeCached(1, 4, 5, 0);
    }
    gfxSetCombinerStageCountCached(1);
    gfxSetNumChansCached(1);
    gfxSetChannelControlCached(4, 0, 1, 1, 0, 0, 2);
    gfxSetCullModeCached(0);
    fn_80307E48(sharedCameraViewMtx(), 0);
    gfxSetCurrentMatrixCached(0);
#if TARGET_PC
    fe10_ribbon_begin(t, t->verts, t, 0);
#endif
    int base = t->count * t->sub - t->x4A;
    if (t->tex != 0) {
        fn_80302B80(0xD, 1);
        fn_80303200(0, 0xD, 1, 4, 0);
        tplGetTextureObject(t->tex, obj, t->x53);
        gfxLoadTextureObjectCached(obj, 0);
        gfxSetTextureGeneratorCountCached(1);
        gfxSetCombinerOpCached(0, 0);
        gfxSetCombinerOrderCached(0, 0, 0, 4);
        gfxSetTextureCoordGenCached(0, 1, 4, 0x3C);
        fn_80304314(0x98, 0, (t->x4A & 0x7FFF) * 2);
        for (int i = 0; i < t->x4A; i++) {
            Vtx* v = &t->verts[i + base];
            f32 tv = 0.00390625 * v->t;
            Pos(v->a.x, v->a.y, v->a.z);
            Col(t->c0[0], t->c0[1], t->c0[2], v->alpha);
            Tc(0.0f, tv);
            Pos(v->b.x, v->b.y, v->b.z);
            Col(t->c0[0], t->c0[1], t->c0[2], v->alpha);
            Tc(1.0f, tv);
        }
    } else {
        gfxSetCombinerOpCached(0, 4);
        gfxSetCombinerOrderCached(0, 0xFF, 0xFF, 4);
        gfxSetTextureGeneratorCountCached(0);
        fn_80304314(0x98, 0, (t->x4A & 0x7FFF) * 2);
        for (int i = 0; i < t->x4A; i++) {
            Vtx* v = &t->verts[i + base];
            Pos(v->c.x, v->c.y, v->c.z);
            Col(t->c0[0], t->c0[1], t->c0[2], v->alpha);
            Pos(v->b.x, v->b.y, v->b.z);
            Col(t->c0[0], t->c0[1], t->c0[2], 0);
        }
        fn_80304314(0x98, 0, (t->x4A & 0x7FFF) * 2);
        for (int i = 0; i < t->x4A; i++) {
            Vtx* v = &t->verts[i + base];
            Pos(v->a.x, v->a.y, v->a.z);
            Col(t->c0[0], t->c0[1], t->c0[2], 0);
            Pos(v->c.x, v->c.y, v->c.z);
            Col(t->c0[0], t->c0[1], t->c0[2], v->alpha);
        }
    }
#if TARGET_PC
    fe10_effect_end();
#endif
    gSceneDrawPassSet(-1);
}
}
