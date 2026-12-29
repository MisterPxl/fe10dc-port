#include "game/names.h"
#include "game/rF_8017F400/drawinl.h"
#pragma auto_inline off
extern "C" {
#if TARGET_PC
extern FE10_PROTO void gfxStateLoadSheetTexture(void*, p32arg, int);
#else
extern void gfxStateLoadSheetTexture(void*, int, int);
#endif
extern void gfxResetState(void);
extern void gfxSetQuadRectOffset(f32, f32, f32, f32, f32, f32);
extern void gfxSelectScreenMatrix(void);
void statusOverlayDrawIcon(void* tex, int n, int a, f32 x, f32 y) {
    gfxStateBegin();
    transformSetTranslateScale(x, y, 105.0f, 1.0f);
    gfxStateLoadSheetTexture(tex, 1, 0x11);
    gfxSetAlphaScale((u8)a);
    gfxStateEnd();
    {
    s16 t = 0x80 - n * 8;
    if (t > 0xE0) t = 0xE0;
    if (t < 0) t = 0;
    gfxDrawBegin(1);
    gfxSetQuadRectOffset(-t, 0.0f, 0.0f, 0.0f, 224.0f, 32.0f);
    }
    drawStateQuadFinish(0);
    gfxDrawEnd();
    gfxResetState();
}

void statusOverlayDrawLabel(void* tex, int a, const char* s, int f, f32 x, f32 y) {
    gfxStateBegin();
    transformSetTranslateScale(x, y - 7.0f, 104.0f, 1.0f);
    gfxSetAlphaScale((u8)a);
    gfxStateEnd();
    if (f == 0) {
        gfxStateBegin();
        gfxStateLoadSheetTexture(tex, 10, 0x11);
        gfxStateEnd();
        gfxDrawBegin(1);
        gfxSetQuadRectOffset(8.0f, -2.0f, 39.0f, 26.0f, 50.0f, 15.0f);
        drawStateQuadFinish(0);
        gfxDrawEnd();
    }
    gfxSelectScreenMatrix();
    textDrawFormattedSized(1.0f, 0.0f, 0xC, 0xC, 1, 0, 1, s);
    gfxResetState();
}

void statusOverlayDrawNumber(void* tex, int n, int a, f32 x, f32 y) {
    int d[4];
    int* p;
    int i;
    if (n > 0x3E7) n = 0x3E7;
    gfxStateBegin();
    transformSetTranslateScale(x, 5.0f + y, 104.0f, 1.0f);
    gfxSetAlphaScale((u8)a);
    gfxStateEnd();
    gfxStateBegin();
    gfxStateLoadSheetTexture(tex, 10, 0x11);
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetQuadRectOffset(0.0f, 10.0f, 1.0f, 27.0f, 37.0f, 13.0f);
    drawStateQuadFinish(0);
    gfxDrawEnd();
    {
    p = d;
    i = 0;
    while (n != 0) {
        i++;
        *p = n % 10;
        n /= 10;
        p++;
    }
    }
    {
    int* p;
    int k;
    int px;
    k = i - 1;
    p = &d[k];
    px = 0x26;
    for (; k >= 0; p--, k--) {
        gfxDrawBegin(1);
        gfxSetQuadRectOffset(px, -1.0f, *p * 0x17 + 1, 1.0f, 22.0f, 25.0f);
        gfxDrawEnd();
        px += 0x16;
    }
    }
    gfxResetState();
}
}
