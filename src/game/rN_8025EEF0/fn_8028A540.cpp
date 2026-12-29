#include "game/names.h"
/* GX state for the framebuffer capture quad */
#include "game/rN_8025EEF0/calls.h"

struct C4 { u8 r, g, b, a; };

extern "C" {

void fn_80308090(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f);
void fn_80312F48(void* m, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f);
void fn_80307D98(void* m, int a);
void fn_80312318(void* m);
void fn_80307E48(void* m, int a);
void gfxSetCurrentMatrixCached(int a);
void fn_803031CC(void);
void fn_80302B80(int a, int b);
void fn_80303200(int a, int b, int c, int d, int e);
void gfxLoadTextureObjectCached(void* p, int a);
void gfxSetCombinerOrderCached(int a, int b, int c, int d);
void gfxSetCombinerStageCountCached(int a);
void gfxSetCombinerColorInputCached(int a, int b, int c, int d, int e);
void gfxSetCombinerColorOpCached(int a, int b, int c, int d, int e, int f);
void gfxSetCombinerAlphaInputCached(int a, int b, int c, int d, int e);
void gfxSetCombinerAlphaOpCached(int a, int b, int c, int d, int e, int f);
void gfxSetTextureGeneratorCountCached(int a);
void gfxSetTextureCoordGenCached(int a, int b, int c, int d);
void gfxSetNumChansCached(int a);
void gfxSetChannelControlCached(int a, int b, int c, int d, int e, int f, int g);
void gfxSetChannelAmbientColorCached(int a, C4 c);
void gfxSetChannelMaterialColorCached(int a, C4 c);
void gfxSetIndirectStageCountCached(int a);
void fn_80306B24(int a);
void gfxSetCombinerSwapModeCached(int a, int b, int c);
void fn_80306FD8(int a, int b, int c, int d, int e);
void gfxSetBlendModeCached(int a, int b, int c, int d);
void gfxSetDepthModeCached(int a, int b, int c);
void gfxSetAlphaCompareCached(int a, int b, int c, int d, int e);

void displayState2dSetup(void* tex) {
    u8 m2[0x40];
    u8 m1[0x30];
    C4 ca = {0xFF, 0xFF, 0xFF, 0xFF};
    C4 cb = {0, 0, 0, 0xFF};
    fn_80308090(0.0f, 0.0f, 608.0f, 448.0f, -1.0f, 1.0f);
    fn_80312F48(m2, 0.0f, 448.0f, 0.0f, 608.0f, -100.0f, 100.0f);
    fn_80307D98(m2, 1);
    fn_80312318(m1);
    fn_80307E48(m1, 0x1B);
    gfxSetCurrentMatrixCached(0x1B);
    fn_803031CC();
    fn_80302B80(9, 1);
    fn_80302B80(0xD, 1);
    fn_80303200(7, 9, 0, 3, 0);
    fn_80303200(7, 0xD, 1, 3, 0);
    gfxLoadTextureObjectCached(tex, 0);
    gfxSetCombinerOrderCached(0, 0, 0, 4);
    gfxSetCombinerStageCountCached(1);
    gfxSetCombinerColorInputCached(0, 0xF, 10, 8, 0xF);
    gfxSetCombinerColorOpCached(0, 0, 0, 0, 1, 0);
    gfxSetCombinerAlphaInputCached(0, 7, 7, 7, 5);
    gfxSetCombinerAlphaOpCached(0, 0, 0, 0, 1, 0);
    gfxSetTextureGeneratorCountCached(1);
    gfxSetTextureCoordGenCached(0, 1, 4, 0x3C);
    gfxSetNumChansCached(1);
    gfxSetChannelControlCached(4, 0, 0, 0, 0, 0, 2);
    gfxSetChannelAmbientColorCached(4, cb);
    gfxSetChannelMaterialColorCached(4, ca);
    gfxSetIndirectStageCountCached(0);
    fn_80306B24(0);
    gfxSetCombinerSwapModeCached(0, 0, 0);
    fn_80306FD8(0, 0, 1, 2, 3);
    gfxSetBlendModeCached(1, 4, 5, 0);
    gfxSetDepthModeCached(1, 3, 0);
    gfxSetAlphaCompareCached(7, 0, 0, 7, 0);
}

}
