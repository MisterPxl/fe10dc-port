#include "game/names.h"
#include "game/rF_8017F400/types.h"
#pragma auto_inline off
extern "C" {
typedef struct RGBA { u8 r, g, b, a; } RGBA;
}
struct C4 { u8 r, g, b, a;
  C4& operator=(const RGBA& o) { r = o.r; g = o.g; b = o.b; a = o.a; return *this; }
};
extern "C" {
typedef struct MInn { u8 pad[0xB8]; u32 xB8; u8 padBC[0xCD - 0xBC]; u8 xCD; } MInn;
#if TARGET_PC
typedef struct MObj {
    u8 x0[0x10];
    FE10_P32(MInn) x10;
    u8 x14[0xB9];
    u8 xCD;
} MObj;
#else
typedef struct MObj {
    u8 x0[0x10];
    MInn* x10;
    u8 x14[0xB9];
    u8 xCD;
} MObj;
#endif
#if TARGET_PC   /* Wii layout: 32-bit slot */
typedef struct PZ { u8 pad[0x30]; FE10_P32(MObj) m; int x34; int x38; union { u8 x3C; RGBA x3Cc; int x3Ci; }; union { C4 x40; int x40i; }; } PZ;
#else
typedef struct PZ { u8 pad[0x30]; MObj* m; int x34; int x38; union { u8 x3C; RGBA x3Cc; int x3Ci; }; union { C4 x40; int x40i; }; } PZ;
#endif
#if TARGET_PC
typedef struct PZ2 { u8 pad[0x30]; FE10_P32(MObj) m; int x34; int x38; u8 x3C, x3D; u8 pad3E[2]; } PZ2;
#else
typedef struct PZ2 { u8 pad[0x30]; MObj* m; int x34; int x38; u8 x3C, x3D; u8 pad3E[2]; } PZ2;
#endif
extern void* nodeTableFirstResultForScript(void*, void*, void*);
extern void* procChildSpawnByPriority(void*, void*);
extern void nodeDestroy(void*);
extern void procBuildNodeMatchTarget(void* p, void* arg);
extern void nodeUnblock(void*);
extern void gActorSetRgb(void*, u8, u8, u8);
extern void gActorSetAlpha(void*, u8);
extern f32 easeOutCurve(int, f32, f32, f32, f32);
extern f32 easeInCurve(int, f32, f32, f32, f32);
extern void* sceneryRootGet(void);
extern void sceneryLampLightingUpdate(void*);
extern void sceneryApplyWeather(void*);
extern void gParticleSystemFastForward(void*);
extern u8 lbl_8038AD60[], lbl_8038ADA8[], lbl_8038ADD0[];
static inline void Refresh(void) {
    void* r = sceneryRootGet();
    if (r) {
        sceneryLampLightingUpdate(r);
        sceneryApplyWeather(r);
    }
}
#define SETCOL(NAME, CLS) \
void NAME(MObj* m, void* parent, RGBA c, int t) { \
    void* e = nodeTableFirstResultForScript(CLS, (void*)procBuildNodeMatchTarget, m); \
    if (e) nodeDestroy(e); \
    if (t == 0) { \
        RGBA z = c; \
        void* a = m->x14; \
        gActorSetRgb(a, z.r, z.g, z.b); \
        gActorSetAlpha(a, z.a); \
    } else { \
        PZ* p = (PZ*)procChildSpawnByPriority(CLS, parent); \
        p->x40 = c; \
        p->x38 = t; \
        p->m = m; \
    } \
}
SETCOL(procBuildColorSpawn, lbl_8038AD60)
void procBuildBrightDtor(PZ* p) {
    p->m->xCD = p->x40i;
    Refresh();
}
void procBuildBrightUpdate(PZ* p) {
    f32 v;
    p->x34++;
    v = easeInCurve(2, p->x3Ci, p->x40i, p->x38, p->x34);
    p->m->xCD = (int)v;
    Refresh();
    if (p->x38 == p->x34) nodeUnblock(p);
}
void procBuildBrightSpawn(MObj* m, void* parent, int v, int t) {
    void* e = nodeTableFirstResultForScript(lbl_8038ADA8, (void*)procBuildNodeMatchTarget, m);
    if (e) nodeDestroy(e);
    if (t == 0) {
        m->xCD = v;
        Refresh();
    } else {
        PZ* p = (PZ*)procChildSpawnByPriority(lbl_8038ADA8, parent);
        p->x40i = v;
        p->x38 = t;
        p->m = m;
    }
}
void procBuildFlashDtor(PZ* p) {
    RGBA c = p->x3Cc;
    void* a = p->m->x14;
    gActorSetRgb(a, c.r, c.g, c.b);
    gActorSetAlpha(a, c.a);
}
SETCOL(procBuildFlashSpawn, lbl_8038ADD0)
void sceneryEntryParticlesFastForward(MObj* m) {
    if (m->x10->xB8 & 0x400) gParticleSystemFastForward(m->x14);
}
typedef struct Pt { f32 x, y, z; } Pt;
#if TARGET_PC   /* Wii layout: 32-bit slots (event command +0x30, its slot +0xA4 set by effectSetSlotAlt) */
typedef struct PVI { u8 pad[0xA4]; FE10_P32(void) xA4; } PVI;
typedef struct PV { u8 pad[0x30]; FE10_P32(PVI) x30; } PV;
#else
typedef struct PV { u8 pad[0x30]; struct { u8 pad[0xA4]; void* xA4; }* x30; } PV;
#endif
extern char lbl_8036EA00[];
extern BOOL fxEntityJointPositionByName(void*, const char*, Pt*, int, int);
extern void effectSetPositionFromVec(void*, Pt*);
void effectHandPowderFollowHand(PV* p) {
    Pt v;
    if (fxEntityJointPositionByName(p->x30->xA4, lbl_8036EA00, &v, -1, 0)) {
        Pt t = v;
        effectSetPositionFromVec(p, &t);
    }
}
extern u32 fn_8030585C(int, int, int, int, int);
extern void* heapAllocFileCacheMode(u32, const char*, int);
extern void* memset(void*, int, u32);
extern void DCFlushRange(void*, u32);
extern void* gActorOwnerMeshData(void*);
#if TARGET_PC
extern FE10_PROTO void gModelMaterialHookAddByName(void*, const char*, void*, p32arg);
#else
extern void gModelMaterialHookAddByName(void*, const char*, void*, int);
#endif
extern void effectNameBannerMaterialHook(void* p);
#if TARGET_PC
typedef struct NN { u8 pad[0x5C]; f32 x5C; u8 pad60[0x28]; FE10_P32(void) x88; } NN;
#else
typedef struct NN { u8 pad[0x5C]; f32 x5C; u8 pad60[0x28]; void* x88; } NN;
#endif
#if TARGET_PC
typedef struct PW { u8 pad[0x30]; FE10_P32(FE10_P32(NN)) x30; u8 pad34[0xB]; u8 x3F; u8 pad40[0x20]; FE10_P32(void) x60; } PW;
#else
typedef struct PW { u8 pad[0x30]; NN** x30; u8 pad34[0xB]; u8 x3F; u8 pad40[0x20]; void* x60; } PW;
#endif
void effectNameBannerBuffersCreate(PW* p) {
    u32 sz;
    NN* n = *p->x30;
    sz = fn_8030585C(0x80, 0x20, 6, 0, 0);
    p->x60 = heapAllocFileCacheMode(sz, lbl_8036EA00 + 0x24, 0);
    memset(p->x60, 0, sz);
    DCFlushRange(p->x60, sz);
    n->x88 = p;
    gModelMaterialHookAddByName(gActorOwnerMeshData(n), lbl_8036EA00 + 0x25, (void*)effectNameBannerMaterialHook, 2);
    if (p->x3F) n->x5C = 2.0f;
}
#if TARGET_PC
typedef struct UA { u8 pad[0x3F0]; FE10_P32(struct UB) x3F0; } UA;
#else
typedef struct UA { u8 pad[0x3F0]; struct UB* x3F0; } UA;
#endif
#if TARGET_PC
typedef struct UB { u8 pad[0xEC]; FE10_P32(void) xEC; } UB;
#else
typedef struct UB { u8 pad[0xEC]; void* xEC; } UB;
#endif
#if TARGET_PC
typedef struct EE { FE10_P32(UA) a; s16 x4, x6; s16 x8, xA; } EE;
#else
typedef struct EE { UA* a; s16 x4, x6; s16 x8, xA; } EE;
#endif
extern const char* personDisplayName(void*);
static inline UB* EGet(EE* e) {
    if (e->a) return e->a->x3F0;
    return 0;
}
BOOL fighterHpDepletedCheck(EE* e) {
    if (EGet(e)) {
        if (e->x6 <= 0) return 1;
        if (e->xA <= 0) return 1;
    }
    return 0;
}
const char* fighterPersonName(EE* e) {
    UB* b = EGet(e);
    if (b) return personDisplayName(b->xEC);
    return 0;
}

extern f32 lerpFloat(f32, f32, f32, f32);
extern f32 lerpPingPongFloat(int, int, f32, f32);
#if TARGET_PC
typedef struct PQ { u8 pad[0x30]; FE10_P32(MObj) m; int x34; int x38; RGBA a; RGBA b; } PQ;
#else
typedef struct PQ { u8 pad[0x30]; MObj* m; int x34; int x38; RGBA a; RGBA b; } PQ;
#endif
static inline void SetCol(void* a, RGBA c) {
    gActorSetRgb(a, c.r, c.g, c.b);
    gActorSetAlpha(a, c.a);
}
void modelTintEaseUpdate(PQ* p) {
    RGBA c;
    p->x34++;
    c.r = (int)lerpFloat(p->a.r, p->b.r, p->x38, p->x34);
    c.g = (int)lerpFloat(p->a.g, p->b.g, p->x38, p->x34);
    c.b = (int)lerpFloat(p->a.b, p->b.b, p->x38, p->x34);
    c.a = (int)lerpFloat(p->a.a, p->b.a, p->x38, p->x34);
    SetCol(p->m->x14, c);
    if (p->x38 == p->x34) nodeUnblock(p);
}
void procBuildFlashUpdate(PQ* p) {
    RGBA c;
    int t;
    p->x34++;
    t = lerpPingPongFloat(p->x38, p->x34, 0.0f, 256.0f);
    c.r = (int)lerpFloat(p->a.r, p->b.r, 256.0f, t);
    c.g = (int)lerpFloat(p->a.g, p->b.g, 256.0f, t);
    c.b = (int)lerpFloat(p->a.b, p->b.b, 256.0f, t);
    c.a = (int)lerpFloat(p->a.a, p->b.a, 256.0f, t);
    SetCol(p->m->x14, c);
    if (p->x38 == p->x34) nodeUnblock(p);
}
}
