#include "game/names.h"
/* GX screen effects: quads through the write-gather pipe. */
#include "game/rR_80175E5C/types.h"
#if TARGET_PC
#include "fe10/wgpipe.h" /* host: pipe stores go to the GX layer without a store fault */
#endif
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

extern "C" {
void fn_803031CC();
void fn_80302B80(int, int);
void fn_80303200(int, int, int, int, int);
void gfxSetTextureGeneratorCountCached(int);
void gfxSetNumChansCached(int);
void gfxSetChannelControlCached(int, int, int, int, int, int, int);
void gfxSetCombinerStageCountCached(int);
void gfxSetCombinerOrderCached(int, int, int, int);
void gfxSetCombinerOpCached(int, int);
void gfxSetDepthModeCached(int, int, int);
void gfxSetCullModeCached(int);
void gfxSetBlendModeCached(int, int, int, int);
void fn_80304314(int, int, int);
void gSceneDrawPassSet(int);
void* displayRenderModeGet();
void fn_80304CEC(int, void*, int, void*);
void fn_803047B0(u16, u16, u16, u16);
void fn_80304814(u16, u16, int, int);
void fn_80305020(void*, int);
void fn_80303D74();
void fn_803061BC();
#if TARGET_PC
FE10_PROTO void screenRectDrawCornerAlpha(int, int, int, int, p32arg);
#else
void screenRectDrawCornerAlpha(int, int, int, int, int);
#endif
void fn_80305A40(void*, void*, u16, u16, int, int, int, int);
void fn_80305C94(void*, int, int, f32, f32, f32, int, int, int);
void gfxLoadTextureObjectCached(void*, int);
void fn_80312318(void*);
void gfxSetCombinerColorInputCached(int, int, int, int, int);
void gfxSetCombinerColorOpCached(int, int, int, int, int, int);
void gfxSetCombinerAlphaInputCached(int, int, int, int, int);
void gfxSetCombinerAlphaOpCached(int, int, int, int, int, int);
void fn_80307F10(void*, int, int);
void gfxSetTextureCoordGenCached(int, int, int, int);
void gfxSetAlphaCompareCached(int, int, int, int, int);
#if TARGET_PC
void fe10_outline_step(f32* sx, f32* sy);   /* port/rvl-extra/gx_aurora.cpp */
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
static inline void Tc(f32 s, f32 t) {
    FIFOF = s;
    FIFOF = t;
}

void fadeQuadDrawRect(int x, int y, int w, int h) {
    fn_803031CC();
    fn_80302B80(9, 1);
    fn_80302B80(0xB, 1);
    fn_80303200(0, 9, 1, 4, 0);
    fn_80303200(0, 0xB, 1, 5, 0);
    gfxSetTextureGeneratorCountCached(0);
    gfxSetNumChansCached(1);
    gfxSetChannelControlCached(4, 0, 1, 1, 0, 0, 2);
    gfxSetCombinerStageCountCached(1);
    gfxSetCombinerOrderCached(0, 0xFF, 0xFF, 4);
    gfxSetCombinerOpCached(0, 4);
    gfxSetDepthModeCached(0, 3, 0);
    gfxSetCullModeCached(0);
    gfxSetBlendModeCached(1, 0, 7, 0);
    fn_80304314(0x80, 0, 4);
    Pos(x, y, 0.0f);
    Col(0xFF, 0xFF, 0xFF, 0xFF);
    Pos(x + w, y, 0.0f);
    Col(0xFF, 0xFF, 0xFF, 0xFF);
    Pos(x + w, y + h, 0.0f);
    Col(0xFF, 0xFF, 0xFF, 0xFF);
    Pos(x, y + h, 0.0f);
    Col(0xFF, 0xFF, 0xFF, 0xFF);
    gSceneDrawPassSet(-1);
}

#pragma use_lmw_stmw on
void screenCopyToTexture(int x, int y, int w, int h, void* p) {
    u8* m = (u8*)displayRenderModeGet();
    fn_80304CEC(0, m + 0x1A, 0, m + 0x32);
    fn_803047B0(x, y, w, h);
    fn_80304814(w, h, 0x27, 0);
    fn_80305020(p, 0);
    fn_80304CEC(m[0x19], m + 0x1A, 1, m + 0x32);
    fn_80303D74();
    fn_803061BC();
}
#pragma use_lmw_stmw off

void textureRectBlurDraw(
#if TARGET_PC
f32 z, int x, int y, int w, int h, int tw, void* e, void* tex
#else
f32 z, int x, int y, int w, int h, int tw, int e, void* tex
#endif
) {
    u8 t[0x20];
    f32 m1[3][4];
    f32 m2[3][4];
    screenRectDrawCornerAlpha(x, y, w, h, e);
#if TARGET_PC   /* the dark line around the characters: one pixel of the real picture wide */
    f32 stepX = 1.0f, stepY = 1.0f;
    fe10_outline_step(&stepX, &stepY);
#endif
    fn_80305A40(t, tex, w, h, 0x11, 0, 0, 0);
    fn_80305C94(t, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    gfxLoadTextureObjectCached(t, 0);
    gfxLoadTextureObjectCached(t, 1);
    fn_80312318(m1);
#if TARGET_PC
    m1[0][3] = 0.5f * tw * stepX / w;
#else
    m1[0][3] = 0.5f * tw / w;
#endif
    fn_80312318(m2);
#if TARGET_PC
    m2[1][3] = 0.5f * tw * stepY / h;
#else
    m2[1][3] = 0.5f * tw / h;
#endif
    gfxSetTextureGeneratorCountCached(2);
    gfxSetCombinerStageCountCached(2);
    gfxSetNumChansCached(1);
    gfxSetChannelControlCached(4, 0, 1, 1, 0, 0, 2);
    gfxSetCombinerOrderCached(0, 0, 0, 4);
    gfxSetCombinerColorInputCached(0, 0xF, 0xF, 0xF, 0xF);
    gfxSetCombinerColorOpCached(0, 0, 0, 0, 1, 0);
    gfxSetCombinerAlphaInputCached(0, 4, 7, 7, 7);
    gfxSetCombinerAlphaOpCached(0, 0, 0, 0, 0, 0);
    gfxSetCombinerOrderCached(1, 1, 1, 0xFF);
    gfxSetCombinerColorInputCached(1, 0xF, 0xF, 0xF, 0);
    gfxSetCombinerColorOpCached(1, 0, 0, 0, 1, 0);
    gfxSetCombinerAlphaInputCached(1, 4, 7, 7, 0);
    gfxSetCombinerAlphaOpCached(1, 1, 0, 0, 0, 0);
    fn_80307F10(m1, 0x1E, 1);
    fn_80307F10(m2, 0x21, 1);
    fn_803031CC();
    fn_80302B80(9, 1);
    fn_80302B80(0xD, 1);
    fn_80303200(0, 9, 1, 4, 0);
    fn_80303200(0, 0xD, 1, 4, 0);
    gfxSetTextureCoordGenCached(0, 1, 4, 0x1E);
    gfxSetTextureCoordGenCached(1, 1, 4, 0x21);
    gfxSetAlphaCompareCached(6, 1, 0, 3, 0xFF);
    gfxSetDepthModeCached(0, 3, 0);
    gfxSetBlendModeCached(1, 6, 7, 0);
    gfxSetCullModeCached(0);
    fn_80304314(0x80, 0, 4);
    Pos(x, y, z);
    Tc(0.0f, 0.0f);
    Pos(x + w, y, z);
    Tc(1.0f, 0.0f);
    Pos(x + w, y + h, z);
    Tc(1.0f, 1.0f);
    Pos(x, y + h, z);
    Tc(0.0f, 1.0f);
    gSceneDrawPassSet(-1);
}
}
