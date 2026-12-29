#include "game/names.h"
/* frameBandDrawTall (round 22, agent r22b): class `sched`, 2 words differ.
 * Draw a gradient-coloured textured quad: render flags fl|2, quad at (x, y) with the size of
 * src, corner colours g[0..3]; flip bit 0 mirrors horizontally (swapping the top colour
 * pair), bit 1 vertically (swapping the bottom pair), bits 8/9 call gfxQuadRotateUvBackward/fn_800806E0.
 * Built with tools/equiv/mkself.py from rR_80175E5C/fn_801D60D0.cpp and the fragment in
 * rR_80175E5C/wip/fn_801D60D0.cpp (no change needed).
 * Remaining: in the two colour swaps (std::swap with Color's self-checking assignment) the
 * `&a != &b` addresses are formed in the other order, and the four colour-argument
 * addresses for gfxSetVertexColours are set up in the opposite order (same registers and values).
 * symcheck --anon --xargs: 27 blocks, 0 differ.
 */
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

void spriteQuadDrawRect(int x, int y, int w, int h, int fl, Rect* src, int flip);

void spriteQuadDrawRectAlt(int x, int y, int w, int h, int fl, Rect* src, int flip);

void frameQuadDrawStyled(int x, int y, int w, int h, int fl, const Color& c, int flip);

void frameBandDrawTop(int x, int y, int fl, Rect* src, const Color& c, int flip);

void spriteQuadDrawTinted(int x, int y, int w, int h, int fl, Rect* src, const Color& c, int flip);

void spriteQuadDrawTintedSheet2(int x, int y, int w, int h, int fl, Rect* src, const Color& c, int flip);

void tintedFrameQuadDrawSheet(int x, int y, int w, int h, int fl, Rect* src, const Color& c, int flip);

void tintedIconQuadDrawPalette(int x, int y, int w, int h, int fl, Rect* src, const Color& c, int flip);


}
static inline void Swap(Color& a, Color& b) {
    u32 t = *(u32*)&a; /* the original copies a word here and bytes everywhere else */
    a = b;
    b = *(Color*)&t;
}

extern "C" {
void panelBorderCornersDraw(int x, int y, int w, int h, int fl, const Color& c);



}

/* ---- from build/tmp/r22b/fr_5ec.cpp ---- */
extern "C" {
extern "C" {
void frameBandDrawTall(int x, int y, int fl, Rect* src, const Color* g, int flip) {
    gfxStateBegin();
    gfxStateLoadTexture(0, fl | 2);
    gfxStateEnd();
    Color c0 = g[0];
    Color c1 = g[1];
    Color c2 = g[2];
    Color c3 = g[3];
    gfxDrawBegin(3);
    gfxSetQuadRect(x, y, (s16)(src->x1 - src->x0), (s16)(src->y1 - src->y0));
    if (flip & 1) {
        gfxQuadFlipU();
        Swap(c0, c1);
    }
    if (flip & 2) {
        gfxQuadFlipV();
        Swap(c2, c3);
    }
    drawStateQuadFinish(0);
    if (flip & 0x100) gfxQuadRotateUvBackward();
    if (flip & 0x200) gfxQuadRotateUvForward();
    gfxSetVertexColours(c0, c1, c2, c3);
    gfxDrawEnd();
}

}
}
