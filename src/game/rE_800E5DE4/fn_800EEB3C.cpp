#include "game/names.h"
#include "game/rE_800E5DE4/types.h"
#pragma auto_inline off
#if TARGET_PC
typedef struct GProc { u8 pad[0x3C]; FE10_P32(void) font; u8 pad40[7]; u8 b47; } GProc;
#else
typedef struct GProc { u8 pad[0x3C]; void* font; u8 pad40[7]; u8 b47; } GProc;
#endif
extern "C" {
extern int lbl_804CA498;
extern int lbl_804CA49C;
extern int lbl_804CA4A0;
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
extern void transformSetTranslateScale(f32, f32, f32, f32);
#if TARGET_PC
extern FE10_PROTO void gfxStateLoadSheetTexture(void*, p32arg, int);
#else
extern void gfxStateLoadSheetTexture(void*, int, int);
#endif
extern void gfxSetAlphaScale(u8);
extern void gfxResetState(void);
extern void gfxDepthAdd(f32);
extern void* textColourGet(int);
extern void numberDrawDigits(int, int, int, void*, int, int, int, int, int, int);
extern void gfxDrawBegin(int);
extern void gfxSetQuadRectOffset(f32, f32, f32, f32, f32, f32);
extern void drawStateQuadFinish(int);
extern void gfxDrawEnd(void);
extern void gfxSetQuadRect(f32, f32, f32, f32);
extern void gfxSetQuadUvRect(f32, f32, f32, f32);
extern void gfxSetQuadCorner2Pos(f32, f32);
static inline const int& Min(const int& a, const int& b) { return b < a ? b : a; }
void gaugeRowsDraw(GProc* p, int alpha, int v1, int v2, int flag, f32 x, f32 y) {
    f32 z = 400.0f;
    if (flag) z -= 1.0f;
    gfxStateBegin();
    transformSetTranslateScale(x, y, z, 1.0f);
    gfxSetAlphaScale(alpha);
    gfxStateEnd();
    s16 yy = 0x1A;
    s16 n = (v2 - 1) / 30 + 1;
    int ca = 0x3B;
    int cb = 0x3F;
    for (int i = 0; i < n; i++) {
        if (v2 < 0) break;
        gfxStateBegin();
        gfxStateLoadSheetTexture(p->font, 0x15, 0x11);
        gfxStateEnd();
        gfxDrawBegin(1);
        gfxSetQuadRectOffset(ca, yy, 0.0f, 0.0f, 4.0f, 16.0f);
        drawStateQuadFinish(0);
        gfxDrawEnd();
        gfxStateBegin();
        gfxStateLoadSheetTexture(p->font, 0x16, 0x11);
        gfxStateEnd();
        gfxDrawBegin(10);
        gfxSetQuadRect(cb, yy + 1, Min(v2, lbl_804CA498) * 5, 16.0f);
        gfxSetQuadUvRect(0.0f, 0.0f, 5.0f, 16.0f);
        gfxSetQuadCorner2Pos(0.0f, 0.0f);
        gfxDrawEnd();
        gfxStateBegin();
        gfxStateLoadSheetTexture(p->font, 0x17, 0x11);
        gfxStateEnd();
        gfxDrawBegin(1);
        gfxSetQuadRectOffset(Min(v2, lbl_804CA49C) * 5 + cb, yy, 0.0f, 0.0f, 7.0f, 16.0f);
        drawStateQuadFinish(0);
        gfxDrawEnd();
        if (v1 > 0) {
            gfxStateBegin();
            gfxDepthAdd(-0.1f);
            gfxStateLoadSheetTexture(p->font, 0x18, 0x11);
            gfxStateEnd();
            gfxDrawBegin(10);
            gfxSetQuadRect(cb, yy + 3, Min(v1, lbl_804CA4A0) * 5, 16.0f);
            gfxSetQuadUvRect(0.0f, 0.0f, 5.0f, 16.0f);
            gfxSetQuadCorner2Pos(0.0f, 0.0f);
            gfxDrawEnd();
        }
        gfxStateBegin();
        gfxDepthAdd(0.1f);
        gfxStateEnd();
        yy += 0xF;
        v1 -= 30;
        v2 -= 30;
    }
    gfxResetState();
}
}
