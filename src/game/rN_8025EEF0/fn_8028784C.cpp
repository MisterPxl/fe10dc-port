#include "game/names.h"
/* Gradient bar: fades in over 16 pixels and out over 16 */
#include "game/rN_8025EEF0/prim2d.h"

struct C4 { u8 r, g, b, a; };

extern "C" {

void gfxSetQuadCorner0(f32 x, f32 y, f32 u, f32 v);
void gfxSetQuadCorner1(f32 x, f32 y, f32 u, f32 v);
#if TARGET_PC
FE10_PROTO void gfxSetVertexColours(fe10_rgba, fe10_rgba, fe10_rgba, fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80080940(a0, a1, a2, a3) gfxSetVertexColours(*(const fe10_rgba*)(a0), *(const fe10_rgba*)(a1), *(const fe10_rgba*)(a2), *(const fe10_rgba*)(a3))  /* FE10_PROTO */
#else
void gfxSetVertexColours(C4* a, C4* b, C4* c, C4* d);
#endif

static const C4 k0 = {0x57, 0x49, 0x32, 0x00};
static const C4 k1 = {0x57, 0x49, 0x32, 0xFF};
static const C4 k2 = {0x57, 0x49, 0x32, 0x00};
static const C4 k3 = {0x57, 0x49, 0x32, 0xFF};
static const C4 k4 = {0x57, 0x49, 0x32, 0xFF};
static const C4 k5 = {0x57, 0x49, 0x32, 0xFF};
static const C4 k6 = {0x57, 0x49, 0x32, 0xFF};
static const C4 k7 = {0x57, 0x49, 0x32, 0xFF};
static const C4 k8 = {0x57, 0x49, 0x32, 0xFF};
static const C4 k9 = {0x57, 0x49, 0x32, 0x00};
static const C4 k10 = {0x57, 0x49, 0x32, 0xFF};
static const C4 k11 = {0x57, 0x49, 0x32, 0x00};

static inline void grad(C4 a, C4 b, C4 c, C4 d) { gfxSetVertexColours(&a, &b, &c, &d); }

void resultReportBannerDraw(f32 x, f32 y) {
    gfxStateBegin();
    gfxStateLoadTexture(0, 0x12);
    gfxStateEnd();
    gfxDrawBegin(3);
    gfxSetQuadCorner0(x, y, 0.0f, 0.0f);
    gfxSetQuadCorner1(16.0f + x, 1.0f + y, 0.0f, 0.0f);
    grad(k0, k1, k2, k3);
    drawStateQuadFinish(0);
    gfxDrawEnd();
    gfxDrawBegin(3);
    gfxSetQuadCorner0(16.0f + x, y, 0.0f, 0.0f);
    gfxSetQuadCorner1(430.0f + x - 16.0f, 1.0f + y, 0.0f, 0.0f);
    grad(k4, k5, k6, k7);
    drawStateQuadFinish(0);
    gfxDrawEnd();
    gfxDrawBegin(3);
    gfxSetQuadCorner0(430.0f + x - 16.0f, y, 0.0f, 0.0f);
    gfxSetQuadCorner1(430.0f + x, 1.0f + y, 0.0f, 0.0f);
    grad(k8, k9, k10, k11);
    drawStateQuadFinish(0);
    gfxDrawEnd();
}

}
