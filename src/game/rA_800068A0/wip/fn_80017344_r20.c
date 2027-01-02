#if TARGET_PC
#include "fe10/effect_replay.h"
#endif
#include "game/names.h"
/* Round 20 draft, NOT at a counted level (check_regs.py: other): gParticleLinesDraw. Self-contained, complete source. Instruction count ours 186 orig 186. What differs: same size; int-to-float conversions use each other's stack slots and one lha/xoris pair is scheduled across the gfxSetCombinerOpCached call boundary, one fmuls targets f0 instead of f31. */
#include "game/rA_800068A0/types.h"

/* Particle/trail material drawing (draws 0x4C-byte particles through the GX
 * FIFO) and the per-segment draw loop. */

typedef struct Vec { f32 x, y, z; } Vec;
typedef f32 Mtx[3][4];

#if TARGET_PC   /* write-gather pipe on the host (fe10/wgpipe.h) */
#define GXFIFO_F32 fe10_wgpipe.f32
#define GXFIFO_U8 fe10_wgpipe.u8
#else
#define GXFIFO_F32 (*(volatile f32*)0xCC008000)
#define GXFIFO_U8 (*(volatile u8*)0xCC008000)
#endif

typedef struct Part {
    Vec p;        /* 0x00 */
    Vec v;        /* 0x0C */
    f32 age;      /* 0x18 */
    f32 x1C;
    f32 size;     /* 0x20 */
    u8 pad24[8];
    u8 r, g, b, a;/* 0x2C */
    u8 pad30[0x1C];
} Part;

typedef struct Seg {
    u8 pad0[6];
    u16 flags;    /* 0x06 */
    u8 pad8[2];
    s16 mat;      /* 0x0A */
    u8 padC[0x10];
    u16 node;     /* 0x1C */
    u16 count;    /* 0x1E */
    s16 s20, s22; /* unused here */
    u8 pad24[0x10];
} Seg;

typedef struct NodeF {
    u8 pad[0xC];
    u32 flags;
} NodeF;

#if TARGET_PC
extern FE10_PROTO void gCameraNearPlaneMatrix(void *, Mtx);
#else
extern void gCameraNearPlaneMatrix(int, Mtx);
#endif
extern void matrixGetTranslation(const Mtx, Vec*);
extern void fn_803128AC(Mtx, f32, f32, f32);
extern void fn_80312378(const Mtx, const Mtx, Mtx);
extern void matrixRotationRemover(const Mtx, Mtx);
extern void* sharedCameraViewMtx(void);
extern void fn_80312444(const void*, Mtx);
extern void matrixTranslationOnly(const Mtx, Mtx);
extern void matrixYawToFaceCamera(const Mtx, Mtx);
extern void fn_80312344(const Mtx, Mtx);
extern void matrixTranslationOnlyNegated(const Mtx, Mtx);
extern void fn_80312494(const Mtx, Mtx);
extern void fn_80312318(Mtx);
void gParticleDrawMatrixBuild(Seg* s, const NodeF* n, Mtx src, Mtx out);


typedef struct Tex { u16 x0; u8 pad2; u8 x3; } Tex;
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
typedef struct MatF {
    u8 pad[4];
    u16 flags;
    u8 x6;
    u8 x7;
    u8 pad8[0xC];
    FE10_P32(Tex) tex;
} MatF;
#else
typedef struct MatF {
    u8 pad[4];
    u16 flags;
    u8 x6;
    u8 x7;
    u8 pad8[0xC];
    Tex* tex;
} MatF;
#endif
typedef struct Anim { s32 x0; } Anim;
typedef struct Key { u8 pad[0xA]; s16 id; } Key;

extern void gMaterialResourcesReset(void);
extern u32 gMaterialTevStageAlloc(void);
extern u32 gMaterialTexCoordAlloc(void);
extern u32 gMaterialTexMapAlloc(void);
extern void* gMaterialTextureObjectLoad(void*, Tex*);
extern void gfxLoadTextureObjectCached(void*, int);
extern void gfxSetCombinerOrderCached(int, int, int, int);
extern void gfxSetCombinerOpCached(int, int);
extern void gfxSetCombinerColorInputCached(int, int, int, int, int);
extern void gfxSetCombinerColorOpCached(int, int, int, int, int, int);
extern void gfxSetCombinerAlphaInputCached(int, int, int, int, int);
extern void gfxSetCombinerAlphaOpCached(int, int, int, int, int, int);
extern int gAnimSampleTexRotate(Anim*, s16, f32*, f32);
extern int gAnimSampleTexTransU(Anim*, s16, f32*, f32);
extern int gAnimSampleTexTransV(Anim*, s16, f32*, f32);
extern int gAnimSampleTexScaleU(Anim*, s16, f32*, f32);
extern int gAnimSampleTexScaleV(Anim*, s16, f32*, f32);
extern void gfxSetTextureCoordGenCached(int, int, int, int);
extern void gMaterialIndirectWarpSetup(MatF*, Mtx);
extern u32 gMaterialTevStageCount(void);
extern u32 gMaterialTexCoordCount(void);
extern u32 gMaterialIndStageCount(void);
extern void gfxSetCombinerStageCountCached(u8);
extern void gfxSetTextureGeneratorCountCached(u8);
extern void gfxSetIndirectStageCountCached(u8);
int gParticleTextureStageSetup(Key* k, MatF* m, void* b, Anim* an);


static inline void gxPos3(f32 x, f32 y, f32 z) {
    GXFIFO_F32 = x;
    GXFIFO_F32 = y;
    GXFIFO_F32 = z;
}
static inline void gxCol4(u8 r, u8 g, u8 b, u8 a) {
    GXFIFO_U8 = r;
    GXFIFO_U8 = g;
    GXFIFO_U8 = b;
    GXFIFO_U8 = a;
}

extern void* gActorOwnerSkeleton(void*);
extern void gfxSetCullModeCached(int);
extern void fn_803031CC(void);
extern void fn_80302B80(int, int);
extern void fn_80303200(int, int, int, int, int);
extern void fn_80307E48(void*, int);
extern void gfxSetCurrentMatrixCached(int);
extern void* gAnimSkeletonNodeAt(void*, u16);
extern void fn_80312DB4(const Mtx, const void*, void*);
extern void fn_8030456C(u8, int);
extern void fn_80304314(int, int, int);
extern void fn_803045A0(int, int, int);

#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
typedef struct MatH { u8 pad[6]; u8 x6; u8 pad7[0xD]; FE10_P32(Tex) tex; } MatH;
#else
typedef struct MatH { u8 pad[6]; u8 x6; u8 pad7[0xD]; Tex* tex; } MatH;
#endif
void gParticlePointsDraw(void* a, Seg* s, Part* p, MatH* m, void* x);


static inline f32 fx6f(s16 v) { return 0.015625f * v; }
extern void matrixCopyWithoutTranslation(const Mtx, Mtx);
extern void fn_80304538(u8, int);

void gParticleLinesDraw(void* a, Seg* s, Part* p);

typedef struct AnimInfo { u8 pad[6]; u16 n; Seg segs[1]; } AnimInfo;
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
typedef struct AnimState { u8 pad[0x30]; FE10_P32(AnimInfo) info; FE10_P32(u8) buf; } AnimState;
#else
typedef struct AnimState { u8 pad[0x30]; AnimInfo* info; u8* buf; } AnimState;
#endif
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
typedef struct GAct { u8 pad[0x54]; FE10_P32(AnimState) s; } GAct;
#else
typedef struct GAct { u8 pad[0x54]; AnimState* s; } GAct;
#endif
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
typedef struct ResM { u8 pad[0x34]; FE10_P32(u8) mats; } ResM;
#else
typedef struct ResM { u8 pad[0x34]; u8* mats; } ResM;
#endif
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
typedef struct BufE { u8 pad[0xC]; FE10_P32(Part) parts; u8 pad10[4]; } BufE;
#else
typedef struct BufE { u8 pad[0xC]; Part* parts; u8 pad10[4]; } BufE;
#endif
typedef struct MatX { u8 pad[4]; u16 x4; u8 pad6; u8 x7; } MatX;

extern ResM* gActorOwnerMeshData(GAct*);
extern void gActorOwnerClip(GAct*);
extern void* gActorInheritedPoseMatrices(GAct*);
extern void* gActorOwnerTexturePack(GAct*);
extern void gModelPassStateBegin(GAct*, int);
extern int gMaterialPassStateEnd(MatX*);
extern void gfxSetNumChansCached(int);
extern void gfxSetChannelControlCached(int, int, int, int, int, int, int);
extern void gModelBlendStateSet(MatX*);
extern void gParticleBillboardDraw(GAct*, BufE*, Seg*, MatX*, void*);
extern void gParticleTrailDraw(GAct*, BufE*, Seg*, MatX*, void*);
extern void gModelPassStateEnd(GAct*, int);
extern Vec lbl_80360DEC;
void gParticleSystemDraw(GAct* a);


static inline f32 fpow(f32 b, f32 s, int n) {
    int i;
    for (i = 1; i < n; i++) {
        s *= b;
    }
    return s;
}

f32 easeOutCurve(f32 a, f32 b, f32 x, f32 y, int n);

f32 easeInCurve(f32 a, f32 b, f32 x, f32 y, int n);

extern void fn_80313484(const void*, const void*, Vec*);
extern f32 fn_80313508(const Vec*);
void splineTangentsBalance(Vec* a, Vec* b, Vec* c, Vec* d);


typedef struct RMode { u8 pad[0x19]; u8 x19; u8 a1A[0x18]; u8 a32[7]; } RMode;
extern RMode* displayRenderModeGet(void);
extern void fn_80304CEC(int, u8*, int, u8*);
extern void fn_803047B0(u16, u16, u16, u16);
extern void fn_80304814(u16, u16, int, int);
#if TARGET_PC
extern FE10_PROTO void fn_80305020(void *, u8);
#else
extern void fn_80305020(int, u8);
#endif
extern void fn_80303D74(void);
extern void fn_803061BC(void);

#pragma use_lmw_stmw on

#if TARGET_PC
FE10_PROTO void screenRectCopyToTexture(int x, int y, int w, int h, int dw, int dh, void *, int fmt, u8 clr);
#else
void screenRectCopyToTexture(int x, int y, int w, int h, int dw, int dh, int t, int fmt, u8 clr);
#endif

#pragma use_lmw_stmw off

typedef struct PKey { s16 x0, y0, z0, x, y, z; } PKey;
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
typedef struct PSeg {
    u8 pad[6];
    u16 flags;
    u8 pad8[0x18];
    FE10_P32(PKey) keys;       /* 0x20 */
    u8 pad24[0x10];
} PSeg;
#else
typedef struct PSeg {
    u8 pad[6];
    u16 flags;
    u8 pad8[0x18];
    PKey* keys;       /* 0x20 */
    u8 pad24[0x10];
} PSeg;
#endif
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
typedef struct PBuf {
    f32 cur;
    f32 delta;
    s16 lo, hi;
    FE10_P32(Part) parts;
    u8 pad10[4];
} PBuf;
#else
typedef struct PBuf {
    f32 cur;
    f32 delta;
    s16 lo, hi;
    Part* parts;
    u8 pad10[4];
} PBuf;
#endif
typedef struct PInfo { u8 pad[6]; u16 n; PSeg segs[1]; } PInfo;
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
typedef struct PState { u8 pad[0x30]; FE10_P32(PInfo) info; FE10_P32(PBuf) buf; } PState;
#else
typedef struct PState { u8 pad[0x30]; PInfo* info; PBuf* buf; } PState;
#endif
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
typedef struct PActor { u8 pad[0x54]; FE10_P32(PState) s; f32 x58; f32 x5C; } PActor;
#else
typedef struct PActor { u8 pad[0x54]; PState* s; f32 x58; f32 x5C; } PActor;
#endif

extern f32 gAnimGetTime(PActor*);

void gParticleEmittersTimeStep(PActor* a);

#pragma use_lmw_stmw off
/* ---- from rA_800068A0/wip/fn_80017344.c ---- */
/* gParticleLinesDraw: near miss, 19 of 186 words differ. Depends on types and helpers from ../fn_80016368.c; goes there in address order. */
void gParticleLinesDraw(void* a, Seg* s, Part* p) {
    void* res = gActorOwnerSkeleton(a);
    Mtx mv;
    Mtx rot;
    Vec w;
    Vec v;
    f32 k;
    int n;
    int i;
    gfxSetCullModeCached(0);
    fn_803031CC();
    fn_80302B80(9, 1);
    fn_80302B80(0xB, 1);
    fn_80303200(0, 9, 1, 4, 0);
    fn_80303200(0, 0xB, 1, 5, 0);
    gfxSetTextureGeneratorCountCached(0);
    gfxSetCombinerStageCountCached(1);
    gfxSetCombinerOrderCached(0, 0xFF, 0xFF, 4);
    gfxSetCombinerOpCached(0, 4);
    k = fx6f(*(s16*)((u8*)s + 0x14));
    n = fx6f(*(s16*)((u8*)s + 0x10));
    if (n > 0x28) {
        n = 0x28;
    }
    fn_80307E48(sharedCameraViewMtx(), 0);
    gfxSetCurrentMatrixCached(0);
#if TARGET_PC   /* compiled as C++ */
    gParticleDrawMatrixBuild(s, (const NodeF*)gAnimSkeletonNodeAt(res, s->node), mv, mv);
#else
    gParticleDrawMatrixBuild(s, gAnimSkeletonNodeAt(res, s->node), mv, mv);
#endif
    matrixCopyWithoutTranslation(mv, rot);
    fn_80304538(6.0f * n, 0);
    for (i = 0; i < s->count; i++, p++) {
        if (!(p->age < 0.0f) && p->a != 0) {
            fn_80312DB4(mv, p, &w);
            fn_80312DB4(rot, &p->v, &v);
#if TARGET_PC
            fe10_particle_begin(a, s, p, p->age);
#endif
            fn_80304314(0xA8, 0, 2);
            gxPos3(w.x, w.y, w.z);
            gxCol4(p->r, p->g, p->b, p->a);
            gxPos3(w.x - v.x * p->size, w.y - v.y * p->size, w.z - v.z * p->size);
            gxCol4(p->r, p->g, p->b, p->a * k);
#if TARGET_PC
            fe10_effect_end();
#endif
        }
    }
}