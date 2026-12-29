#include "game/names.h"
/* gParticleEmittersTimeStep: exact (round m4, m4-c). From equiv/fn_800156C8.c: declarations first, k read before p, len as the only named local. */
/* symcheck: r21 review. Fixed: `k = s->keys` is now read after the two `b->lo/b->hi` resets, as in the original (the
   draft read it before them: a load moved across two stores; harmless unless segs and buf overlap, but now gone). Still
   `sched`, 7 words. Left flagged: block 3 only, an artefact (the two int-to-float temporaries sit in each other's stack
   slot 0x8/0x10; both high words are set in the prologue, the compare and the kept value are the same). */
/* Round 20, functionally equal (check_regs.py: sched): gParticleEmittersTimeStep. Self-contained. fn_80016368.c with exported bodies removed plus the draft from wip/fn_800156C8.c. Moved (harmless): the two int-to-float conversion temporaries use each other's stack slot (0x8/0x10), so their stw/lfd pairs are interleaved differently; before the second inner loop the two sth resets are scheduled before instead of after the lwz of the vertex pointer. */
#include "game/rA_800068A0/types.h"
#if TARGET_PC
#include "fe10/calm.h"
#include "fe10/wgpipe.h" /* host: pipe stores go to the GX layer without a store fault */
#endif

/* Particle/trail material drawing (draws 0x4C-byte particles through the GX
 * FIFO) and the per-segment draw loop. */

typedef struct Vec { f32 x, y, z; } Vec;
typedef f32 Mtx[3][4];

#if TARGET_PC
#define GXFIFO_F32 fe10_wgpipe.f32
#else
#define GXFIFO_F32 (*(volatile f32*)0xCC008000)
#endif
#if TARGET_PC
#define GXFIFO_U8 fe10_wgpipe.u8
#else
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

extern void gCameraNearPlaneMatrix(int, Mtx);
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
#if TARGET_PC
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

#if TARGET_PC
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
#if TARGET_PC
typedef struct AnimState { u8 pad[0x30]; FE10_P32(AnimInfo) info; FE10_P32(u8) buf; } AnimState;
#else
typedef struct AnimState { u8 pad[0x30]; AnimInfo* info; u8* buf; } AnimState;
#endif
#if TARGET_PC
typedef struct GAct { u8 pad[0x54]; FE10_P32(AnimState) s; } GAct;
#else
typedef struct GAct { u8 pad[0x54]; AnimState* s; } GAct;
#endif
#if TARGET_PC
typedef struct ResM { u8 pad[0x34]; FE10_P32(u8) mats; } ResM;
#else
typedef struct ResM { u8 pad[0x34]; u8* mats; } ResM;
#endif
#if TARGET_PC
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
extern void fn_80305020(int, u8);
extern void fn_80303D74(void);
extern void fn_803061BC(void);

#pragma use_lmw_stmw on

void screenRectCopyToTexture(int x, int y, int w, int h, int dw, int dh, int t, int fmt, u8 clr);

#pragma use_lmw_stmw off

typedef struct PKey { s16 x0, y0, z0, x, y, z; } PKey;
#if TARGET_PC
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
#if TARGET_PC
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
#if TARGET_PC
typedef struct PState { u8 pad[0x30]; FE10_P32(PInfo) info; FE10_P32(PBuf) buf; } PState;
#else
typedef struct PState { u8 pad[0x30]; PInfo* info; PBuf* buf; } PState;
#endif
#if TARGET_PC
typedef struct PActor { u8 pad[0x54]; FE10_P32(PState) s; f32 x58; f32 x5C; } PActor;
#else
typedef struct PActor { u8 pad[0x54]; PState* s; f32 x58; f32 x5C; } PActor;
#endif

extern f32 gAnimGetTime(PActor*);

void gParticleEmittersTimeStep(PActor* a);

#pragma use_lmw_stmw off
/* ---- from rA_800068A0/wip/fn_800156C8.c ---- */
/* gParticleEmittersTimeStep: near miss, 47 of 141 words differ. Depends on types and helpers from ../fn_80016368.c; goes there in address order. */
void gParticleEmittersTimeStep(PActor* a) {
    PState* st;
    f32 frame;
    PInfo* info;
    PSeg* s;
    PBuf* b;
    int i;
    st = a->s;
    frame = gAnimGetTime(a);
    info = st->info;
    i = 0;
    b = st->buf;
    s = info->segs;
    for (; i < info->n; i++, s++, b++) {
        if (s->flags & 0x10) {
#if TARGET_PC
            b->delta = a->x5C * fe10_calm_rate();   /* free-running particles do not use the frame step */
#else
            b->delta = a->x5C;
#endif
            b->cur += b->delta;
            {
                f32 len = b->hi - b->lo;
                if (b->cur > b->hi) {
                    b->cur = b->cur - len;
                }
            }
        } else {
            f32 d = frame - b->cur;
            b->delta = d;
            b->cur = frame;
            if (d < 0.0f) {
                Part* p;
                PKey* k = s->keys;
                int j;
                p = b->parts;
                b->cur = a->x58;
                b->delta = 0.0f;
                b->lo = 0;
                b->hi = 0;
                for (j = 0; j < *(u16*)((u8*)s + 0x1E); j++, k = (PKey*)((u8*)k + 0xC), p++) {
                    p->p.x = 0.015625f * k->x;
                    p->p.y = 0.015625f * k->y;
                    p->p.z = 0.015625f * k->z;
                    p->v.x = 0.0f;
                    p->v.y = 0.0f;
                    p->v.z = 0.0f;
                    p->age = -1.0f;
                    p->x1C = 0.0f;
                    p->size = 1.0f;
                    *(f32*)((u8*)p + 0x24) = 1.0f;
                    p->r = 0xFF;
                    p->g = 0xFF;
                    p->b = 0xFF;
                    p->a = 0;
                    ((u8*)p)[0x48] = 0;
                    ((u8*)p)[0x49] = 0;
                }
                if (s->flags & 0x10) {
                    b->lo = 0x2710;
                    b->hi = -0x2710;
                    k = s->keys;
                    for (j = 0; j < *(u16*)((u8*)s + 0x1E); j++, k = (PKey*)((u8*)k + 0xC)) {
                        if (b->lo > k->y0) {
                            b->lo = k->y0;
                        }
                        if (b->hi < k->y0 + 1) {
                            b->hi = k->y0 + 1;
                        }
                    }
                }
            }
        }
    }
}