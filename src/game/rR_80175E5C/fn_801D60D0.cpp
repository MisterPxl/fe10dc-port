#include "game/names.h"
/* Window sheet sprite primitives. */
#include "game/rR_80175E5C/types.h"
extern "C" {
extern u8 lbl_8041EF60[0x20];
extern u8 lbl_8041EF80[0x20];
}

extern "C" {
#define FLIP_TAIL(flip)             \
    if (flip & 1) gfxQuadFlipU();    \
    if (flip & 2) gfxQuadFlipV();    \
    if (flip & 0x100) gfxQuadRotateUvBackward(); \
    if (flip & 0x200) gfxQuadRotateUvForward();

void spriteQuadDrawRect(int x, int y, int w, int h, int fl, Rect* src, int flip) {
    if (w == 0 || h == 0) return;
    gfxStateBegin();
    gfxStateLoadTexture(lbl_8041EF60, fl | 1);
    gfxStateEnd();
    int mode = 1;
    if (flip & 0x300) mode = 2;
    gfxDrawBegin(mode);
    gfxSetQuadRectOffset(x, y, src->x0, src->y0, w, h);
    FLIP_TAIL(flip)
    gfxDrawEnd();
}

void spriteQuadDrawRectAlt(int x, int y, int w, int h, int fl, Rect* src, int flip) {
    if (w == 0 || h == 0) return;
    gfxStateBegin();
    gfxStateLoadTexture(lbl_8041EF60, fl | 1);
    gfxStateEnd();
    int mode = 1;
    if (flip & 0x300) mode = 2;
    gfxDrawBegin(mode);
    gfxSetQuadRect(x, y, w, h);
    gfxSetQuadUvRect(src->x0, src->y0, (s16)(src->x1 - src->x0), (s16)(src->y1 - src->y0));
    FLIP_TAIL(flip)
    gfxDrawEnd();
}

void frameQuadDrawStyled(int x, int y, int w, int h, int fl, const Color& c, int flip) {
    gfxStateBegin();
    gfxStateLoadTexture(0, fl | 2);
    gfxStateEnd();
    int mode = 1;
    if (flip & 0x300) mode = 2;
    gfxDrawBegin(mode);
    gfxSetQuadRect(x, y, w, h);
    FLIP_TAIL(flip)
    gfxSetColourPacked(c);
    gfxDrawEnd();
}

void frameBandDrawTop(int x, int y, int fl, Rect* src, const Color& c, int flip) {
    gfxStateBegin();
    gfxStateLoadTexture(0, fl | 2);
    gfxStateEnd();
    int mode = 1;
    if (flip & 0x300) mode = 2;
    gfxDrawBegin(mode);
    gfxSetQuadRect(x, y, (s16)(src->x1 - src->x0), (s16)(src->y1 - src->y0));
    FLIP_TAIL(flip)
    gfxSetColourPacked(c);
    gfxDrawEnd();
}

void spriteQuadDrawTinted(int x, int y, int w, int h, int fl, Rect* src, const Color& c, int flip) {
    if (w == 0 || h == 0) return;
    gfxStateBegin();
    gfxStateLoadTexture(lbl_8041EF60, fl | 1);
    gfxStateEnd();
    int mode = 1;
    if (flip & 0x300) mode = 2;
    gfxDrawBegin(mode);
    gfxSetQuadRectOffset(x, y, src->x0, src->y0, w, h);
    FLIP_TAIL(flip)
    gfxSetColourPacked(c);
    gfxDrawEnd();
}

void spriteQuadDrawTintedSheet2(int x, int y, int w, int h, int fl, Rect* src, const Color& c, int flip) {
    if (w == 0 || h == 0) return;
    gfxStateBegin();
    gfxStateLoadTextureAndPalette(lbl_8041EF60, lbl_8041EF80, 0, fl | 1);
    gfxStateEnd();
    int mode = 1;
    if (flip & 0x300) mode = 2;
    gfxDrawBegin(mode);
    gfxSetQuadRectOffset(x, y, src->x0, src->y0, w, h);
    FLIP_TAIL(flip)
    gfxSetColourPacked(c);
    gfxDrawEnd();
}

void tintedFrameQuadDrawSheet(int x, int y, int w, int h, int fl, Rect* src, const Color& c, int flip) {
    if (w == 0 || h == 0) return;
    gfxStateBegin();
    gfxStateLoadTexture(lbl_8041EF60, fl | 1);
    gfxStateEnd();
    int mode = 1;
    if (flip & 0x300) mode = 2;
    gfxDrawBegin(mode);
    gfxSetQuadRect(x, y, w, h);
    gfxSetQuadUvRect(src->x0, src->y0, (s16)(src->x1 - src->x0), (s16)(src->y1 - src->y0));
    FLIP_TAIL(flip)
    gfxSetColourPacked(c);
    gfxDrawEnd();
}

void tintedIconQuadDrawPalette(int x, int y, int w, int h, int fl, Rect* src, const Color& c, int flip) {
    if (w == 0 || h == 0) return;
    gfxStateBegin();
    gfxStateLoadTextureAndPalette(lbl_8041EF60, lbl_8041EF80, 0, fl | 1);
    gfxStateEnd();
    int mode = 1;
    if (flip & 0x300) mode = 2;
    gfxDrawBegin(mode);
    gfxSetQuadRect(x, y, w, h);
    gfxSetQuadUvRect(src->x0, src->y0, (s16)(src->x1 - src->x0), (s16)(src->y1 - src->y0));
    FLIP_TAIL(flip)
    gfxSetColourPacked(c);
    gfxDrawEnd();
}

}
static inline void Swap(Color& a, Color& b) {
    u32 t = *(u32*)&a; /* the original copies a word here and bytes everywhere else */
    a = b;
    b = *(Color*)&t;
}

extern "C" {


void panelBorderCornersDraw(int x, int y, int w, int h, int fl, const Color& c) {
    gfxStateBegin();
    gfxStateLoadTexture(0, fl | 2);
    gfxStateEnd();
    gfxDrawBegin(4);
    gfxSetQuadCorners(0.5f + x, 0.5f + y, 0.5f + w, 0.5f + h);
    gfxSetColourPacked(c);
    gfxDrawEnd();
}


}
