#include "game/names.h"
/* windowCaptionTextDraw: 90 of 136 words differ */
void windowCaptionTextDraw(Widget* w, void* a) {
    int ww;
    s16 pad;
    w->v2C();
    w->v18(a);
    gfxStateBegin();
    gfxDepthAdd(-1.0f);
    gfxStateLoadTexture(0, F(w, int, 0x38) | 0x13);
    gfxStateEnd();
    pad = F(w, s16, 0x5C);
    ww = F(w, s16, 0xE) - F(w, s16, 0xA);
    int x = F(w, s16, 0x58);
    int sh = !(F(w, u32, 0x40) >> 31);
    s16 room = (s16)ww - (x + pad);
    if (WIDSEL(w, sh) != NULL) {
        switch (F(w, int, 0x4C)) {
        case 0:
            break;
        case 1:
            x = (s16)(x + ((room - textWidthEscaped(WIDSEL(w, sh), -1, F(w, f32, 0x54))) >> 1));
            break;
        case 2:
            x = (s16)((s16)ww - (pad + textWidthEscaped(WIDSEL(w, sh), -1, F(w, f32, 0x54))));
            break;
        default:
            break;
        }
        int h = (s16)(F(w, s16, 0x10) - F(w, s16, 0xC));
        s16 vp = F(w, s16, 0x5A);
        int y = (vp + (h - textLineHeightScaled(-1, F(w, f32, 0x54)))) >> 1;
        gfxDrawBegin(5);
        gfxSetQuadPos((s16)x, y);
        gfxSetQuadCorner1Y(F(w, f32, 0x54));
        gfxSetColourPacked(*(Color*)textColourGet(F(w, u8, 0x50)));
        gfxAppendText((F(w, u32, 0x40) >> 31) == 0 ? (char*)w + 0x41 : F(w, char*, 0x48));
    gfxDrawEnd();
    }
}

