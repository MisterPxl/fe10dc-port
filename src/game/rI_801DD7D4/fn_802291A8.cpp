#include "game/names.h"
/* windowBarGradientDraw: horizontal gradient bar made of n segments (left cap, n-2 middles, right cap),
   each segment drawn as a coloured quad plus two overlay textures. */
#include "game/rI_801DD7D4/types.h"
#pragma auto_inline off

extern "C" {

struct C4 { u8 r, g, b, a; };
struct Tex { u8 d[0x20]; u16 w, h; };

void* talkTplGet(void);
f32 easeValue(int mode, f32 from, f32 to, f32 t, f32 dur);
void tplGetTextureObject(void* arc, Tex* t, int id);
u16 fn_80305DF8(Tex* t);
u16 fn_80305E0C(Tex* t);
void gfxStateBegin(void);
void gfxStateEnd(void);
void gfxStateLoadTexture(Tex* t, int fmt);
void gfxDrawBegin(int);
void gfxSetAlpha(int);
void drawStateQuadFinish(int);
#if TARGET_PC
FE10_PROTO void gfxSetVertexColours(fe10_rgba, fe10_rgba, fe10_rgba, fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80080940(a0, a1, a2, a3) gfxSetVertexColours(*(const fe10_rgba*)(a0), *(const fe10_rgba*)(a1), *(const fe10_rgba*)(a2), *(const fe10_rgba*)(a3))  /* FE10_PROTO */
#else
void gfxSetVertexColours(C4*, C4*, C4*, C4*);
#endif
void gfxSetQuadRect(f32 x, f32 y, f32 w, f32 h);
void gfxDrawEnd(void);
void gfxDepthAddScoped(f32);

}

static inline void grad(C4 c1, C4 c2, int i, int n, C4& lo, C4& hi) {
    lo.r = (int)easeValue(0, c1.r, c2.r, i, n);
    lo.g = (int)easeValue(0, c1.g, c2.g, i, n);
    lo.b = (int)easeValue(0, c1.b, c2.b, i, n);
    lo.a = (int)easeValue(0, c1.a, c2.a, i, n);
    hi.r = (int)easeValue(0, c1.r, c2.r, i + 1, n);
    hi.g = (int)easeValue(0, c1.g, c2.g, i + 1, n);
    hi.b = (int)easeValue(0, c1.b, c2.b, i + 1, n);
    hi.a = (int)easeValue(0, c1.a, c2.a, i + 1, n);
}

static inline void load(Tex& t, int id) {
    tplGetTextureObject(talkTplGet(), &t, id);
    t.w = fn_80305DF8(&t);
    t.h = fn_80305E0C(&t);
}

static inline void cols(C4 a, C4 b, C4 c, C4 d) {
    gfxSetVertexColours(&a, &b, &c, &d);
}

static inline void rect(int x, int y, Tex& t) {
    gfxSetQuadRect(x, y, t.w, t.h);
}

static inline void drawBase1(Tex* bind) {
    gfxStateBegin();
    gfxStateLoadTexture(bind, 0x10);
    gfxStateEnd();
    gfxDrawBegin(3);
}

static inline void drawBase2(int x, int y, Tex& t) {
    rect(x, y, t);
    drawStateQuadFinish(0);
    gfxDrawEnd();
    gfxDepthAddScoped(-1.0f);
}

#define drawBase(x, y, t, bind, lo, hi) \
    drawBase1(bind); \
    cols(lo, hi, lo, hi); \
    drawBase2(x, y, t)

static inline void drawAdd(int x, int y, Tex& t, int id) {
    load(t, id);
    gfxStateBegin();
    gfxStateLoadTexture(&t, 0x20);
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetAlpha(0x16);
    rect(x, y, t);
    gfxDrawEnd();
    gfxDepthAddScoped(-1.0f);
}

static inline void drawTop(int x, int y, Tex& t, int id) {
    load(t, id);
    gfxStateBegin();
    gfxStateLoadTexture(&t, 0x10);
    gfxStateEnd();
    gfxDrawBegin(1);
    rect(x, y, t);
    gfxDrawEnd();
    gfxDepthAddScoped(2.0f);
}

extern "C" void windowBarGradientDraw(int x, int y, int n, const C4* c1, const C4* c2) {
    Tex t;
    C4 lo, hi;
    int i = 0;
    int j;
    int xx;

    if (talkTplGet() == 0) return;

    grad(*c1, *c2, i++, n, lo, hi);
    load(t, 9);
    drawBase(x, y, t, &t, lo, hi);
    drawAdd(x, y, t, 6);
    drawTop(x, y, t, 3);
    xx = x + t.w;

    for (j = 0; j < n - 2; j++) {
        grad(*c1, *c2, i++, n, lo, hi);
        drawBase(xx, y, t, 0, lo, hi);
        drawAdd(xx, y, t, 7);
        drawTop(xx, y, t, 4);
        xx += t.w;
    }

    grad(*c1, *c2, i, n, lo, hi);
    load(t, 10);
    drawBase(xx, y, t, &t, lo, hi);
    drawAdd(xx, y, t, 8);
    drawTop(xx, y, t, 5);
}
