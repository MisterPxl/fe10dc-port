#include "game/names.h"
#include "game/rL_80133EB4/types.h"
#if TARGET_PC
#include "fe10/wgpipe.h" /* host: pipe stores go to the GX layer without a store fault */
#endif
struct Mtx { f32 m[12]; };
struct Tex { u8 p[0x20]; };
struct Color { u8 r, g, b, a; };
#if TARGET_PC
struct Wk { u8 pad[0x3C]; FE10_P32(void) x3c; };
#else
struct Wk { u8 pad[0x3C]; void* x3c; };
#endif
#if TARGET_PC
struct MM {
    u8 pad0[0x14];
    FE10_P32(Wk) x14;
    u8 pad18[0x57 - 0x18];
    u8 x57;
    u8 pad58[0x5C - 0x58];
    f32 x5c;
    u8 pad60[0xD0 - 0x60];
    f32 scale;
    Vec xd4;
    u8 pade0[4];
    u8 xe4[0x30];
};
#else
struct MM {
    u8 pad0[0x14];
    Wk* x14;
    u8 pad18[0x57 - 0x18];
    u8 x57;
    u8 pad58[0x5C - 0x58];
    f32 x5c;
    u8 pad60[0xD0 - 0x60];
    f32 scale;
    Vec xd4;
    u8 pade0[4];
    u8 xe4[0x30];
};
#endif
#if TARGET_PC
#define FIFO fe10_wgpipe.f32
#else
#define FIFO (*(volatile f32*)0xCC008000)
#endif
extern "C" {
static const Color sC1 = {0, 0, 0, 0xFF};
static const Color sC2 = {0, 0xFF, 0, 0xFF};
extern u8 lbl_80413D50[];
extern MM* sceneryRootGet(void);
extern void* gCameraGetActive(void);
extern int mapWaterReflectionMatrix(void*, Mtx*, f32);
extern void gCameraCopyState(void*, void*);
extern void gCameraSetActive(void*);
extern void gCameraSetScissorBox(void*, int, int, int, int);
extern void gCameraSetViewport(void*, f32, f32, f32, f32);
#if TARGET_PC
extern FE10_PROTO void gCameraSetPerspective(p32arg);
#else
extern void gCameraSetPerspective(int);
#endif
extern void fn_80312378(void*, void*, void*);
extern void gCameraViewProjRebuild(void*);
extern void gLightsUploadCacheInvalidate(void);
extern u32* sceneryReflectModelGet(MM*, int);
extern void gModelDrawAllLayers(void*);
extern void sceneryToggleEntryFlags(MM*, u32);
extern void sceneryDrawEntriesByFlags(MM*, u32, u32);
extern void fn_803047B0(int, int, int, int);
extern void fn_80304814(int, int, int, int);
extern void fn_80305020(void*, int);
extern void matrixCopyWithoutTranslation(void*, void*);
extern void* sharedCameraViewMtx(void);
extern void fn_80307E48(void*, int);
extern void gfxSetCurrentMatrixCached(int);
extern void gfxSetNumChansCached(int);
#if TARGET_PC
extern FE10_PROTO void gfxSetChannelAmbientColorCached(int, fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_800218A8(a0, a1) gfxSetChannelAmbientColorCached(a0, *(const fe10_rgba*)(a1))  /* FE10_PROTO */
#else
extern void gfxSetChannelAmbientColorCached(int, Color*);
#endif
#if TARGET_PC
extern FE10_PROTO void gfxSetChannelMaterialColorCached(int, fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80021958(a0, a1) gfxSetChannelMaterialColorCached(a0, *(const fe10_rgba*)(a1))  /* FE10_PROTO */
#else
extern void gfxSetChannelMaterialColorCached(int, Color*);
#endif
extern void gfxSetChannelControlCached(int, int, int, int, int, int, int);
extern void gfxSetCombinerStageCountCached(int);
extern void gfxSetCombinerOrderCached(int, int, int, int);
extern void gfxSetCombinerOpCached(int, int);
extern void fn_80305A40(void*, void*, int, int, int, int, int, int);
extern void fn_80305C94(void*, int, int, int, int, int, f32, f32, f32);
extern void gfxLoadTextureObjectCached(void*, int);
extern void gCameraLightProjectionMatrix(void*, void*);
extern void fn_80307F10(void*, int, int);
extern void gfxSetTextureCoordGenCached(int, int, int, int);
extern void gfxSetTextureGeneratorCountCached(int);
extern void gfxSetDepthModeCached(int, int, int);
extern void gfxSetAlphaCompareCached(int, int, int, int, int);
extern void gfxSetBlendModeCached(int, int, int, int);
extern void gfxSetCullModeCached(int);
extern void fn_803031CC(void);
extern void fn_80302B80(int, int);
extern void fn_80303200(int, int, int, int, int);
extern void fn_80304314(int, int, int);
#if TARGET_PC
extern FE10_PROTO void gCameraResetScreenRect(p32arg);
#else
extern void gCameraResetScreenRect(int);
#endif
extern void gSceneDrawPassSet(int);
extern void fn_80303D74(void);
extern void fn_803061BC(void);

void mapWaterReflectionRender(void) {
    Wk* w;
    MM* mm = sceneryRootGet();
    if (mm == 0) return;
    w = mm->x14;
    if (w == 0) return;
    if (mm->x57 == 0) return;
    Mtx md;
    Mtx ma;
    Mtx m7;
    Mtx m4;
    Tex tex;
    Vec v = mm->xd4;
    f32 h = mm->x5c * (5.0f * mm->scale);
    h += v.y;
    void* cam = gCameraGetActive();
    u8* q = lbl_80413D50;
    mapWaterReflectionMatrix(cam, &md, h);
    gCameraCopyState(cam, q);
    gCameraSetActive(q);
    gCameraSetScissorBox(q, 0, 0, 0x130, 0x1C0);
    gCameraSetViewport(q, 0.0f, 0.0f, 304.0f, 448.0f);
    gCameraSetPerspective(0);
    fn_80312378(q + 0xA4, &md, q + 0xA4);
    gCameraViewProjRebuild(q);
    gLightsUploadCacheInvalidate();
    u32* p = sceneryReflectModelGet(mm, 0);
    if (p) {
        u32 f = *p;
        *p = (f ^ 0x8000000) | 0x8000;
        gModelDrawAllLayers(p);
        *p = f;
    }
    sceneryToggleEntryFlags(mm, 0x8000000);
    sceneryDrawEntriesByFlags(mm, 0x40, 0);
    sceneryDrawEntriesByFlags(mm, 0x8000000, 0xC0);
    sceneryToggleEntryFlags(mm, 0x8000000);
    fn_803047B0(0, 0, 0x130, 0x1C0);
    fn_80304814(0x130, 0x1C0, 4, 0);
    fn_80305020(w->x3c, 0);
    for (int i = 1; i < 8; i++) {
        u32* p2 = sceneryReflectModelGet(mm, i);
        if (p2) {
            u32 f = *p2;
            *p2 = (f ^ 0x8000000) | 0x8000;
            gModelDrawAllLayers(p2);
            *p2 = f;
        }
    }
    matrixCopyWithoutTranslation(mm->xe4, &m4);
    fn_80312378(sharedCameraViewMtx(), &m4, &m4);
    fn_80307E48(&m4, 0);
    gfxSetCurrentMatrixCached(0);
    gfxSetNumChansCached(1);
    {
        Color c = sC1;
        gfxSetChannelAmbientColorCached(4, &c);
    }
    {
        Color c = sC2;
        gfxSetChannelMaterialColorCached(4, &c);
    }
    gfxSetChannelControlCached(4, 0, 0, 0, 0, 0, 2);
    gfxSetCombinerStageCountCached(1);
    gfxSetCombinerOrderCached(0, 0xFF, 0xFF, 4);
    gfxSetCombinerOpCached(0, 4);
    fn_80305A40(&tex, w->x3c, 0x130, 0x1C0, 4, 0, 0, 0);
    fn_80305C94(&tex, 1, 1, 0, 0, 0, 0.0f, 0.0f, 0.0f);
    gfxLoadTextureObjectCached(&tex, 0);
    matrixCopyWithoutTranslation(mm->xe4, &ma);
    gCameraLightProjectionMatrix(q, &m7);
    fn_80312378(&m7, &ma, &m4);
    fn_80307F10(&m4, 0x1E, 0);
    gfxSetTextureCoordGenCached(0, 0, 0, 0x1E);
    gfxSetCombinerOrderCached(0, 0, 0, 4);
    gfxSetCombinerOpCached(0, 3);
    gfxSetTextureGeneratorCountCached(1);
    gfxSetDepthModeCached(1, 4, 1);
    gfxSetAlphaCompareCached(0, 0, 1, 7, 0);
    gfxSetBlendModeCached(0, 1, 1, 0);
    gfxSetCullModeCached(0);
    fn_803031CC();
    fn_80302B80(9, 1);
    fn_80303200(0, 9, 1, 4, 0);
    {
        f32 k = 64.0f * (5.0f * mm->scale);
        fn_80304314(0x98, 0, 4);
        f32 n = -k;
        FIFO = n;
        FIFO = h;
        FIFO = n;
        FIFO = k;
        FIFO = h;
        FIFO = n;
        FIFO = n;
        FIFO = h;
        FIFO = k;
        FIFO = k;
        FIFO = h;
        FIFO = k;
    }
    gCameraResetScreenRect(0);
    gCameraSetActive(cam);
    gLightsUploadCacheInvalidate();
    gSceneDrawPassSet(-1);
    fn_803047B0(0, 0, 0x130, 0x1C0);
    fn_80304814(0x130, 0x1C0, 4, 0);
    fn_80305020(w->x3c, 1);
    fn_80303D74();
    fn_803061BC();
}
}
