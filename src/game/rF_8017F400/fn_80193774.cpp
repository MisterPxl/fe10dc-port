#include "game/names.h"
/* laguzGaugeDraw: gauge bar draw (background, numbers, fill, frame). */
#include "game/rF_8017F400/types.h"
extern "C" {
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
extern void transformSetTranslateScale(f32, f32, f32, f32);
#if TARGET_PC
extern FE10_PROTO void gfxStateLoadSheetTexture(void* tex, p32arg, int b);
#else
extern void gfxStateLoadSheetTexture(void* tex, int a, int b);
#endif
extern void gfxDrawBegin(int);
extern void gfxDrawEnd(void);
extern void gfxSetQuadRectOffset(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f);
extern void drawStateQuadFinish(int);
extern u8* textColourGet(int);
extern void numberDrawDigits(int a, int b, int c, void* d, int e, int f, int g, int h, int i, int j);
void laguzGaugeDraw(void* tex, int x, int y, int c, f32 den, f32 num) {
    int w;
    if (c >= 0) {
        gfxStateBegin();
        transformSetTranslateScale(x, y, 100.0f, 1.0f);
        gfxStateLoadSheetTexture(tex, c, 0x11);
        gfxStateEnd();
        gfxDrawBegin(2);
        gfxSetQuadRectOffset(0.0f, 0.0f, 0.0f, 0.0f, 48.0f, 56.0f);
        drawStateQuadFinish(0);
        gfxDrawEnd();
    }
    gfxStateBegin();
    transformSetTranslateScale(x, y, 100.0f, 1.0f);
    gfxStateLoadSheetTexture(tex, 5, 0x11);
    gfxStateEnd();
    numberDrawDigits(0xe9, 0x14, 2, textColourGet(1), 0, 0, 0xe, 0x13, 0xc, num);
    w = 127.0f * num / den;
    if (w > 0) {
        if (w < 2) w = 2;
        gfxStateBegin();
        transformSetTranslateScale(x, y, 100.0f, 1.0f);
        gfxStateLoadSheetTexture(tex, 4, 0x11);
        gfxStateEnd();
        gfxDrawBegin(2);
        gfxSetQuadRectOffset(68.0f, 23.0f, 0.0f, 0.0f, w, 16.0f);
        drawStateQuadFinish(0);
        gfxDrawEnd();
    }
    gfxStateBegin();
    transformSetTranslateScale(x, y, 100.0f, 1.0f);
    gfxStateLoadSheetTexture(tex, 3, 0x11);
    gfxStateEnd();
    gfxDrawBegin(2);
    gfxSetQuadRectOffset(0.0f, 0.0f, 0.0f, 0.0f, 264.0f, 56.0f);
    drawStateQuadFinish(0);
    gfxDrawEnd();
}
}
