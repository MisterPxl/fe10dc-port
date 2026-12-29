#include "game/names.h"
#include "game/rQ_80163178/base.h"
#if TARGET_PC
#include "fe10/wgpipe.h" /* host: pipe stores go to the GX layer without a store fault */
#endif
#pragma use_lmw_stmw on
struct GXC { u8 r, g, b, a; };
struct Mx { f32 m[3][4]; };
struct Mx4 { f32 m[4][4]; };
struct TO { u32 d[8]; };
struct TL { u32 d[3]; };
#if TARGET_PC
struct Mv { u8 pad[0x30]; FE10_P32(void) res; u32 cur; u32 next; u8 pad3C[8]; u32 total; u32 left; };
#else
struct Mv { u8 pad[0x30]; void* res; u32 cur; u32 next; u8 pad3C[8]; u32 total; u32 left; };
#endif
extern "C" {
void gfxStateCachesReset(void);
void fn_80308090(f32, f32, f32, f32, f32, f32);
void fn_80304C74(GXC, u32);
void fn_80307298(int, f32, f32, f32, f32, GXC);
void gfxSetColourUpdateThunk(int);
void gfxSetAlphaUpdateThunk(int);
void gfxSetDepthModeCached(int, int, int);
void gfxSetZCompLocCached(int);
void gfxSetAlphaCompareCached(int, int, int, int, int);
void fn_80312F48(Mx4*, f32, f32, f32, f32, f32, f32);
void fn_80307D98(Mx4*, int);
void gfxSetCullModeCached(int);
void fn_803031CC(void);
void fn_80302B80(int, int);
void fn_80303200(int, int, int, int, int);
void gfxSetNumChansCached(int);
void gfxSetChannelControlCached(int, int, int, int, int, int, int);
void gfxSetChannelAmbientColorCached(int, GXC);
void gfxSetChannelMaterialColorCached(int, GXC);
void gfxSetCombinerStageCountCached(int);
void gfxSetCombinerOrderCached(int, int, int, int);
void gfxSetCombinerOpCached(int, int);
void fn_8030708C(int, int, int);
void gfxSetTextureGeneratorCountCached(int);
void gfxSetTextureCoordGenCached(int, int, int, int);
void gfxSetIndirectStageCountCached(int);
void fn_80306B24(int);
void fn_80312318(Mx*);
void fn_80307E48(Mx*, int);
void fn_80307E98(Mx*, int);
void gfxSetCurrentMatrixCached(int);
void gfxSetBlendModeCached(int, int, int, int);
void tplGetCiTextureAndPalette(void*, TO*, TL*, int, u32);
void gfxLoadTextureObjectCached(TO*, int);
void fn_80306054(TL*, int);
void fn_80304314(int, int, int);
}
static const GXC kA = {255, 255, 255, 0};
static const GXC kC0 = {255,255,255,255};
static const GXC kC1 = {255,255,255,255};
static const GXC kC2 = {255,255,255,255};
static const GXC kC3 = {255,255,255,255};
static inline void SetA(int a) {
    GXC c = kA;
    c.a = a;
    gfxSetChannelMaterialColorCached(4, c);
}
static inline void A1(int i, GXC c) {
    gfxSetChannelAmbientColorCached(i, c);
}
static inline void A2(int i, GXC c) {
    gfxSetChannelMaterialColorCached(i, c);
}
static inline void Clr(int z) {
    GXC c;
    *(int*)&c = z;
    fn_80304C74(c, 0xFFFFFF);
}
static inline void Fog(int z) {
    GXC c;
    *(int*)&c = z;
    fn_80307298(0, 0.0f, 0.0f, 0.0f, 0.0f, c);
}
#if TARGET_PC
#define FIFO fe10_wgpipe.s16
#else
#define FIFO (*(volatile s16*)0xCC008000)
#endif
static inline void CaseA(Mv* s) {
    TL tl2;
    TL tl;
    TO to2;
    TO to;
    Mx mv;
    Mx4 pr;
    int z;
        fn_80308090(0.0f, 0.0f, 608.0f, 448.0f, -1.0f, 1.0f);
        z = 0;
         Clr(z);
         Fog(z);
        gfxSetColourUpdateThunk(1);
        gfxSetAlphaUpdateThunk(1);
        gfxSetDepthModeCached(1, 3, 1);
        gfxSetZCompLocCached(1);
        gfxSetAlphaCompareCached(7, 0, 1, 7, 0);
        fn_80312F48(&pr, 0.0f, 448.0f, 0.0f, 608.0f, -100.0f, 100.0f);
        fn_80307D98(&pr, 1);
        gfxSetCullModeCached(0);
        fn_803031CC();
        fn_80302B80(9, 1);
        fn_80302B80(0xd, 1);
        fn_80303200(0, 9, 1, 3, 0);
        fn_80303200(0, 0xd, 1, 3, 0);
        gfxSetNumChansCached(1);
        gfxSetChannelControlCached(4, 0, 0, 0, 0, 0, 2);
        gfxSetChannelControlCached(5, 0, 0, 0, 0, 0, 2);
        A1(4, kC0);
        A1(5, kC1);
        A2(4, kC2);
        A2(5, kC3);
        gfxSetCombinerStageCountCached(1);
        gfxSetCombinerOrderCached(0, 0, 0, 0xff);
        gfxSetCombinerOpCached(0, 3);
        gfxSetAlphaCompareCached(7, 0, 0, 7, 0);
        fn_8030708C(0, 0x11, 0);
        gfxSetTextureGeneratorCountCached(1);
        gfxSetTextureCoordGenCached(0, 1, 4, 0x3c);
        gfxSetIndirectStageCountCached(0);
        fn_80306B24(0);
        fn_80312318(&mv);
        fn_80307E48(&mv, 0);
        fn_80307E98(&mv, 0);
        gfxSetCurrentMatrixCached(0);
        gfxSetBlendModeCached(1, 4, 5, 0);
        tplGetCiTextureAndPalette(s->res, &to, &tl, 0, s->cur);
        gfxLoadTextureObjectCached(&to, 0);
        fn_80306054(&tl, 0);
        fn_80304314(0x80, 0, 4);
        FIFO = z; FIFO = z; FIFO = -100; FIFO = z; FIFO = z;
        FIFO = 0x260; FIFO = z; FIFO = -100; FIFO = 1; FIFO = z;
        FIFO = 0x260; FIFO = 0x1c0; FIFO = -100; FIFO = 1; FIFO = 1;
        FIFO = z; FIFO = 0x1c0; FIFO = -100; FIFO = z; FIFO = 1;
        if (s->next != s->cur) {
            int a;
            s->left--;
            a = 255.9f * ((f32)(s->total - s->left) / (f32)s->total);
            if (s->left == 0) {
                s->cur = s->next;
            }
                    SetA(a);
            gfxSetCombinerStageCountCached(1);
            gfxSetCombinerOrderCached(0, 0, 0, 4);
            gfxSetCombinerOpCached(0, 0);
            tplGetCiTextureAndPalette(s->res, &to2, &tl2, 0, s->next);
            gfxLoadTextureObjectCached(&to2, 0);
            fn_80306054(&tl2, 0);
            fn_80304314(0x80, 0, 4);
            FIFO = 0; FIFO = 0; FIFO = -90; FIFO = 0; FIFO = 0;
            FIFO = 0x260; FIFO = 0; FIFO = -90; FIFO = 1; FIFO = 0;
            FIFO = 0x260; FIFO = 0x1c0; FIFO = -90; FIFO = 1; FIFO = 1;
            FIFO = 0; FIFO = 0x1c0; FIFO = -90; FIFO = 0; FIFO = 1;
        }
        }
extern "C" void openingLogoDraw(Mv* s) {
    Mx4 pr2;
    Mx mv2;
    TO to3;
    TL tl3;
    GXC d0;
    GXC d1;
    int z;
    gfxStateCachesReset();
    switch (s->cur) {
    case 0:
    case 1:
        CaseA(s);
        break;
    case 2: {
        fn_80308090(0.0f, 0.0f, 608.0f, 448.0f, -1.0f, 1.0f);
        z = 0;
        *(int*)&d0 = z;
        fn_80304C74(d0, 0xFFFFFF);
        *(int*)&d1 = z;
        fn_80307298(0, 0.0f, 0.0f, 0.0f, 0.0f, d1);
        gfxSetColourUpdateThunk(1);
        gfxSetAlphaUpdateThunk(1);
        gfxSetDepthModeCached(1, 3, 1);
        gfxSetZCompLocCached(1);
        gfxSetAlphaCompareCached(7, 0, 1, 7, 0);
        fn_80312F48(&pr2, 0.0f, 448.0f, 0.0f, 608.0f, -100.0f, 100.0f);
        fn_80307D98(&pr2, 1);
        gfxSetCullModeCached(0);
        fn_803031CC();
        fn_80302B80(9, 1);
        fn_80302B80(0xd, 1);
        fn_80303200(0, 9, 1, 3, 0);
        fn_80303200(0, 0xd, 1, 3, 0);
        gfxSetNumChansCached(1);
        gfxSetChannelControlCached(4, 0, 0, 0, 0, 0, 2);
        gfxSetChannelControlCached(5, 0, 0, 0, 0, 0, 2);
        gfxSetCombinerStageCountCached(1);
        gfxSetCombinerOrderCached(0, 0, 0, 0xff);
        gfxSetCombinerOpCached(0, 3);
        gfxSetAlphaCompareCached(7, 0, 0, 7, 0);
        fn_8030708C(0, 0x11, 0);
        gfxSetTextureGeneratorCountCached(1);
        gfxSetTextureCoordGenCached(0, 1, 4, 0x3c);
        gfxSetIndirectStageCountCached(0);
        fn_80306B24(0);
        fn_80312318(&mv2);
        fn_80307E48(&mv2, 0);
        fn_80307E98(&mv2, 0);
        gfxSetCurrentMatrixCached(0);
        gfxSetBlendModeCached(1, 4, 5, 0);
        tplGetCiTextureAndPalette(s->res, &to3, &tl3, 0, s->cur);
        gfxLoadTextureObjectCached(&to3, 0);
        fn_80306054(&tl3, 0);
        fn_80304314(0x80, 0, 4);
        FIFO = z; FIFO = z; FIFO = -100; FIFO = z; FIFO = z;
        FIFO = 0x260; FIFO = z; FIFO = -100; FIFO = 1; FIFO = z;
        FIFO = 0x260; FIFO = 0x1c0; FIFO = -100; FIFO = 1; FIFO = 1;
        FIFO = z; FIFO = 0x1c0; FIFO = -100; FIFO = z; FIFO = 1;
        break;
    }
    }
}
