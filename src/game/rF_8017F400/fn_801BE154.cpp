#include "game/names.h"
/* unitInfoFrameQuadDraw (line draw with a soft border): exact (round m25a). Written like the sibling optionMenuFrameQuadDraw (no Body inline) with the
 * width and height as `f32 w, h;` locals computed after the swap. */
#include "game/rF_8017F400/types.h"
#pragma auto_inline off
extern "C" {
struct C4 { u8 r, g, b, a; };
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
#if TARGET_PC
extern FE10_PROTO void gfxStateLoadTexture(p32arg, int);
#else
extern void gfxStateLoadTexture(int, int);
#endif
extern void gfxDrawBegin(int);
extern void gfxSetQuadRect(f32, f32, f32, f32);
extern void gfxSetColour(u8, u8, u8, u8);
extern void drawStateQuadFinish(int);
extern void gfxDrawEnd(void);
void unitInfoFrameQuadDraw(f32 x0, f32 y0, f32 x1, f32 y1, const C4* c) {
    f32 w, h;
    gfxStateBegin();
    gfxStateLoadTexture(0, 0x12);
    gfxStateEnd();
    if (x0 > x1) {
        f32 ty, tx; tx = x0; ty = y0;
        x0 = x1; y0 = y1; x1 = tx; y1 = ty;
    }
    w = x1 - x0;
    h = y1 - y0;
    gfxDrawBegin(4);
    gfxSetQuadRect(x0 - 2.4f, y0, 4.8f + w, h);
    gfxSetColour(c->r, c->g, c->b, c->a >> 2);
    drawStateQuadFinish(0);
    gfxDrawEnd();
    gfxDrawBegin(4);
    gfxSetQuadRect(x0, y0, w, h);
    gfxSetColour(c->r, c->g, c->b, c->a);
    drawStateQuadFinish(0);
    gfxDrawEnd();
}
}
