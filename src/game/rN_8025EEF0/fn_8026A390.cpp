#include "game/names.h"
/* Intro unit-profile bars */
#include "game/rN_8025EEF0/prim2d.h"

#pragma auto_inline off
#pragma use_lmw_stmw on

extern "C" {

void introStatBarDraw(void* tex, int x, int y, int w, int scale, int max, int val) {
    if (val != 0 && max != 0) {
        if (val > max) {
            val = max;
        }
        int len = ((w - 8) * (val * scale)) / (max * 100);
        gfxStateBegin();
        transformSetTranslateScale(x, y, 104.0f, 1.0f);
        gfxStateLoadSheetTexture(tex, 5, 0x11);
        gfxStateEnd();
        gfxDrawBegin(1);
        gfxSetQuadRectOffset(-4.0f, 0.0f, 0.0f, 0.0f, 8.0f, 8.0f);
        drawStateQuadFinish(0);
        gfxDrawEnd();
        gfxStateBegin();
        transformSetTranslateScale(x, y, 104.0f, 1.0f);
        gfxStateLoadSheetTexture(tex, 6, 0x11);
        gfxStateEnd();
        gfxDrawBegin(1);
        gfxSetQuadRectOffset(4.0f, 0.0f, 0.0f, 0.0f, len, 8.0f);
        drawStateQuadFinish(0);
        gfxDrawEnd();
        gfxStateBegin();
        transformSetTranslateScale(x, y, 104.0f, 1.0f);
        gfxStateLoadSheetTexture(tex, 7, 0x11);
        gfxStateEnd();
        gfxDrawBegin(1);
        gfxSetQuadRectOffset(len + 4, 0.0f, 0.0f, 0.0f, 8.0f, 8.0f);
        drawStateQuadFinish(0);
        gfxDrawEnd();
    }
}


void textDrawFormattedSized(int x, int y, int a, int b, int c, f32 s, f32 t, const char* f, ...);
extern char lbl_8037307C[];

#pragma push
#pragma use_lmw_stmw off
void introStatRowDraw(void* tex, const char* msg, int x, int y, int scale, int max, int val) {
    gfxStateBegin();
    gfxStateLoadTexture(0, 0x13);
    transformSetTranslateScale(0.0f, 0.0f, 101.0f, 1.0f);
    gfxStateEnd();
    textDrawFormattedSized((s16)(x + 0x10), (s16)(y - 0xE), 9, 1, 0, 1.0f, 0.0f, messageTextResolve(msg));
    textDrawFormattedSized((s16)(x + 0xAA), (s16)(y - 0xE), 1, 1, 0, 1.0f, 0.0f, lbl_8037307C, val);
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 105.0f, 1.0f);
    gfxStateLoadSheetTexture(tex, 3, 0x11);
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetQuadRectOffset(x, y, 0.0f, 0.0f, 209.0f, 9.0f);
    drawStateQuadFinish(0);
    gfxDrawEnd();
    introStatBarDraw(tex, x + 0x46, y + 2, 0x83, scale, max, val);
}
#pragma pop

}
