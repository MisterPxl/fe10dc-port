#include "game/names.h"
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
extern void gfxSetColour(int, int, int, int);
extern void drawStateQuadFinish(int);
extern void gfxDrawEnd(void);
static inline void Body(f32 x0, f32 y0, f32 x1, f32 y1, const C4* c) {
    gfxStateBegin();
    gfxStateLoadTexture(0, 0x12);
    gfxStateEnd();
    if (x0 > x1) {
        f32 ty, tx; tx = x0; ty = y0;
        x0 = x1; y0 = y1; x1 = tx; y1 = ty;
    }
    x1 -= x0;
    y1 -= y0;
    gfxDrawBegin(4);
    gfxSetQuadRect(x0 - 2.4f, y0, 4.8f + x1, y1);
    gfxSetColour(c->r, c->g, c->b, c->a >> 2);
    drawStateQuadFinish(0);
    gfxDrawEnd();
    gfxDrawBegin(4);
    gfxSetQuadRect(x0, y0, x1, y1);
    gfxSetColour(c->r, c->g, c->b, c->a);
    drawStateQuadFinish(0);
    gfxDrawEnd();
}
void unitInfoFrameQuadDraw(f32 x0, f32 y0, f32 x1, f32 y1, const C4* c) { Body(x0, y0, x1, y1, c); }
}
