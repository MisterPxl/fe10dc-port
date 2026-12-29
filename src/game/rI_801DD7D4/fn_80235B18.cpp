#include "game/names.h"
#include "game/rI_801DD7D4/fn_thp.h"
#if TARGET_PC
#include "fe10/hdmovie.h"
#include "fe10/wgpipe.h" /* host: pipe stores go to the GX layer without a store fault */
#endif
#pragma auto_inline off
extern "C" {
struct C2 { s16 a, b, c, d; };
struct C4 { u8 r,g,b,a; };
void fn_80312318(void*);
void fn_80307E48(void*, int);
void gfxSetCurrentMatrixCached(int);
void gfxSetNumChansCached(int);
void gfxSetChannelControlCached(int,int,int,int,int,int,int);
void gfxSetTextureGeneratorCountCached(int);
void gfxSetTextureCoordGenCached(int,int,int,int);
void fn_803031CC(void);
void fn_80302B80(int,int);
void fn_80303200(int,int,int,int,int);
void gfxSetCombinerStageCountCached(int);
void gfxSetCombinerOrderCached(int,int,int,int);
void gfxSetCombinerColorInputCached(int,int,int,int,int);
void gfxSetCombinerColorOpCached(int,int,int,int,int,int);
void gfxSetCombinerAlphaInputCached(int,int,int,int,int);
void gfxSetCombinerAlphaOpCached(int,int,int,int,int,int);
void gfxSetCombinerKColorSelCached(int,int);
void gfxSetCombinerKAlphaSelCached(int,int);
void gfxSetCombinerSwapModeCached(int,int,int);
void fn_80306E3C(int, C2);
void fn_80306EA0(int, C4);
void fn_80306FD8(int,int,int,int,int);
static const C2 kA = {-90, 0, -114, 135};
static const C4 kB = {0, 0, 0xE2, 0x58};
static const C4 kC = {0xB3, 0, 0, 0xB6};
static const C4 kD = {0xFF, 0, 0xFF, 0x80};
void movieScreenGxStateSet(void) {
    u8 m[0x30];
    fn_80312318(m);
    fn_80307E48(m, 0);
    gfxSetCurrentMatrixCached(0);
    gfxSetNumChansCached(0);
    gfxSetChannelControlCached(4,0,1,1,0,0,2);
    gfxSetChannelControlCached(5,0,1,1,0,0,2);
    gfxSetTextureGeneratorCountCached(2);
    gfxSetTextureCoordGenCached(0,1,4,0x3c);
    gfxSetTextureCoordGenCached(1,1,4,0x3c);
    fn_803031CC();
    fn_80302B80(9,1);
    fn_80302B80(0xd,1);
    fn_80303200(7,9,1,3,0);
    fn_80303200(7,0xd,1,2,0);
    gfxSetCombinerStageCountCached(5);
    gfxSetCombinerOrderCached(0,1,1,0xff);
    gfxSetCombinerColorInputCached(0,0xf,8,0xe,2);
    gfxSetCombinerColorOpCached(0,0,0,0,0,0);
    gfxSetCombinerAlphaInputCached(0,7,4,6,1);
    gfxSetCombinerAlphaOpCached(0,1,0,0,0,0);
    gfxSetCombinerKColorSelCached(0,0xc);
    gfxSetCombinerKAlphaSelCached(0,0x1c);
    gfxSetCombinerSwapModeCached(0,0,0);
    gfxSetCombinerOrderCached(1,1,2,0xff);
    gfxSetCombinerColorInputCached(1,0xf,8,0xe,0);
    gfxSetCombinerColorOpCached(1,0,0,1,0,0);
    gfxSetCombinerAlphaInputCached(1,7,4,6,0);
    gfxSetCombinerAlphaOpCached(1,1,0,0,0,0);
    gfxSetCombinerKColorSelCached(1,0xd);
    gfxSetCombinerKAlphaSelCached(1,0x1d);
    gfxSetCombinerSwapModeCached(1,0,0);
    gfxSetCombinerOrderCached(2,0,0,0xff);
    gfxSetCombinerColorInputCached(2,0xf,8,0xc,0);
    gfxSetCombinerColorOpCached(2,0,0,0,1,0);
    gfxSetCombinerAlphaInputCached(2,4,7,7,0);
    gfxSetCombinerAlphaOpCached(2,0,0,0,1,0);
    gfxSetCombinerSwapModeCached(2,0,0);
    gfxSetCombinerOrderCached(3,0xff,0xff,0xff);
    gfxSetCombinerColorInputCached(3,1,0,0xe,0xf);
    gfxSetCombinerColorOpCached(3,0,0,0,1,0);
    gfxSetCombinerAlphaInputCached(3,7,7,7,7);
    gfxSetCombinerAlphaOpCached(3,0,0,0,1,0);
    gfxSetCombinerSwapModeCached(3,0,0);
    gfxSetCombinerKColorSelCached(3,0xe);
    gfxSetCombinerOrderCached(4,0xff,0xff,0xff);
    gfxSetCombinerColorInputCached(4,0xf,0,0xe,0xf);
    gfxSetCombinerColorOpCached(4,0,0,0,1,0);
    gfxSetCombinerAlphaInputCached(4,6,7,7,7);
    gfxSetCombinerAlphaOpCached(4,0,0,0,1,0);
    gfxSetCombinerSwapModeCached(4,0,0);
    gfxSetCombinerKColorSelCached(4,0xf);
    gfxSetCombinerKAlphaSelCached(4,0x1f);
    fn_80306E3C(1, kA);
    fn_80306EA0(0, kB);
    fn_80306EA0(1, kC);
    fn_80306EA0(2, kD);
    fn_80306FD8(0,0,1,2,3);
}
void DCInvalidateRange(void*, u32);
void fn_80305A40(void*, void*, u16, u16, int, int, int, int);
void fn_80305C94(void*, int, int, int, int, int, f32, f32, f32);
void gfxLoadTextureObjectCached(void*, int);
void fn_80304314(int, int, int);
#if TARGET_PC
#define FF fe10_wgpipe.s16
#else
#define FF (*(volatile s16*)0xCC008000)
#endif
void movieFrameQuadDraw(
#if TARGET_PC
void* y, void* u, void* v, s16 x0, s16 y0, s16 z0, fe10_rgba cv, s16 w, s16 h, s16 tw, s16 th
#else
void* y, void* u, void* v, s16 x0, s16 y0, s16 z0, const C4* c, s16 w, s16 h, s16 tw, s16 th
#endif
) {
#if TARGET_PC
    const C4* c = (const C4*)&cv;
#endif
    u8 ty[0x20], tu[0x20], tv[0x20];
    int wr; int h2; int w2; u8 same = 0;
    if (w == tw && h == th) same = 1;
    wr = same == 0;
#if TARGET_PC   /* host: the picture of a replacement movie, any size (the quad stays the same) */
    {
        int hw, hh;
        const int frame = (u32)(lbl_80420420.fc[3] + lbl_80420420.c0) % lbl_80420420.a50;
        fe10_movie_subtitle_picture(frame);
        if (fe10_hdmovie_planes(frame, &y, &u, &v, &hw, &hh)) {
            w = hw; h = hh; wr = 1;
        }
    }
#endif
    fn_80305A40(ty, y, w, h, 1, 0, 0, 0);
    fn_80305C94(ty, wr, wr, 0, 0, 0, 0.0f, 0.0f, 0.0f);
    gfxLoadTextureObjectCached(ty, 0);
    h2 = h >> 1; w2 = w >> 1;
    fn_80305A40(tu, u, w2, h2, 1, 0, 0, 0);
    fn_80305C94(tu, wr, wr, 0, 0, 0, 0.0f, 0.0f, 0.0f);
    gfxLoadTextureObjectCached(tu, 1);
    fn_80305A40(tv, v, w2, h2, 1, 0, 0, 0);
    fn_80305C94(tv, wr, wr, 0, 0, 0, 0.0f, 0.0f, 0.0f);
    gfxLoadTextureObjectCached(tv, 2);
    fn_80306EA0(3, *c);
    fn_80304314(0x80, 7, 4);
    FF = x0; FF = y0; FF = z0; FF = 0; FF = 0;
    FF = x0 + tw; FF = y0; FF = z0; FF = 1; FF = 0;
    FF = x0 + tw; FF = y0 + th; FF = z0; FF = 1; FF = 1;
    FF = x0; FF = y0 + th; FF = z0; FF = 0; FF = 1;
}
}
