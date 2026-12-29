#include "game/names.h"
/* colourListFrameDraw (0x63C): exact (round m7). From equiv/fn_801DA800.cpp; levers: `sel * 0x1C` as a named function-level
   local `k` declared last (after the loop counter `i`, which shares its register), and `u32 top` so that
   `yb = top + yb` keeps top as the first operand of the add. */
/* functionally equal (check_regs: regs, 4 words). Address is in rF's range; source from rR_80175E5C/wip/fn_801DA800.cpp
   with `yy = y + 3` moved after xx (round 18; fixes the schedule after drawStateMatrixGet). */
/* colourListFrameDraw: 9 of 399 words differ: the sel * 0x1C temporary wants r18 and one yb sum wants other volatile registers. Behind a one-line wrapper the temporary gets r18, but the loop counter and stack slots then change. Compiles on its own. */
/* Tabbed window parts. */
#include "game/rR_80175E5C/types.h"
#include "game/rR_80175E5C/rects.h"

extern "C" {
extern u8 lbl_8041EF60[0x20];
extern void* lbl_804CBDF8;
void spriteQuadDrawRect(s16 x, s16 y, s16 w, s16 h, int fl, Rect* src, int flip);
void spriteQuadDrawRectAlt(s16 x, s16 y, s16 w, s16 h, int fl, Rect* src, int flip);
void spriteQuadDrawTinted(s16 x, s16 y, s16 w, s16 h, int fl, Rect* src, const Color& c, int flip);
void gfxSetQuadCorner2Pos(f32, f32);
void frameQuadDrawStyled(s16 x, s16 y, s16 w, s16 h, int fl, const Color& c, int flip);

#define SPR(i) tplGetTextureObject(lbl_804CBDF8, lbl_8041EF60, i)
static inline void Alpha(f32 v) { gfxStateBegin(); gfxDepthAdd(v); gfxStateEnd(); }
static inline int Add(int a, int b) { return a + b; }
static inline s16 RectH(const Rect& r) { return r.y1 - r.y0; }
struct PC { u8 r, g, b, a; };
static inline void Fill(s16 x, s16 y, s16 w, s16 h, u16 fl, const PC& c) {
    frameQuadDrawStyled(x, y, w, h, fl, Color(c.r, c.g, c.b, c.a), 0);
}

static inline void Tex(void* tex, u16 f) {
    gfxStateBegin();
    gfxStateLoadTexture(tex, f);
    gfxStateEnd();
}

void colourListFrameDraw(s16 x, s16 y, s16 h, int sel, int n, int fl) {
    /*P*/
    Rect* d;
    Rect* b;
    Rect* a = &lbl_804CBCC0;
    void* st;
    s16 xx;
    s16 yy;
    int i;
    int k;
/*E*/
    f32 sv;
    Rect s;
    s.x0 = 0;
    s.y0 = 3;
    s.x1 = 0x1D;
    s.y1 = 0x1F;
    Alpha(0.1f);
    SPR(0x5D);
    spriteQuadDrawRect(x, y - RH(*a) + 4, RW(*a), RH(*a), fl, a, 0);
    SPR(0x5E);
    spriteQuadDrawRect(x, y + h - 4, RW(lbl_804CBCC8), RH(lbl_804CBCC8), fl, &lbl_804CBCC8, 0);
    Alpha(-0.1f);
    b = &lbl_804CBC40;
    SPR(0x42);
    spriteQuadDrawRectAlt(x + RW(*a) - RW(lbl_804CBC40), y, RW(lbl_804CBC40), h, fl, &lbl_804CBC40, 0);
    if (sel < n) {
        k = sel * 0x1C;
        spriteQuadDrawRectAlt(x, y, RW(*b), s.y0 + k, fl, b, 0);
        s16 sh;
        int yb;
        u32 top;
        int h2;
        top = s.y0 + k;
        sh = RectH(s);
        yb = y + sh;
        yb = top + yb;
        h2 = sh + top;
        spriteQuadDrawRectAlt(x, yb, RW(*b), h - h2, fl, b, 0);
    } else {
        spriteQuadDrawRectAlt(x, y, RW(*b), h, fl, b, 0);
    }
    st = drawStateMatrixGet(&sv);
    /*Q*/d = &lbl_804CBC90;
    xx = x - RW(lbl_804CBC90) + 4;
    yy = y + 3;
    for (i = 0; i < n; i++) {
        if (sel == i) {
            Alpha(-0.5f);
            SPR(0x4C);
            spriteQuadDrawRect(xx, yy, RW(*d), RH(*d), fl, d, 0);
            Alpha(0.5f);
            Alpha(0.1f);
            SPR(0x62);
            spriteQuadDrawRectAlt(xx + 2, yy + 2, RW(*d) - 2, RH(s), fl, &s, 0);
            Alpha(-0.1f);
        } else {
            Alpha(0.1f * i + 0.1f);
            SPR(0x4C);
            spriteQuadDrawRect(xx, yy, RW(*d), RH(*d), fl, d, 0);
            Alpha(0.1f);
            SPR(0x62);
            PC q = {0x80, 0x80, 0x80, 0xFF};
            spriteQuadDrawTinted(xx + 2, yy + 2, RW(*d) - 2, RH(s), fl, &s, Color(q.r, q.g, q.b, q.a), 0);
            Alpha(-0.1f);
            Alpha(-(0.1f * i + 0.1f));
        }
        yy = yy + 0x1C;
    }
    drawStateMatrixSetDepth(st, sv);
    Alpha(3.0f);
    SPR(0x62);
    s16 w = RW(lbl_804CBCC0);
    if (w != 0 && h != 0) {
        Tex(lbl_8041EF60, fl | 1);
        gfxDrawBegin(10);
        gfxSetQuadRect(x, y, w, h);
        gfxSetQuadUvRect(lbl_804CBCD0.x0, lbl_804CBCD0.y0, RW(lbl_804CBCD0), RH(lbl_804CBCD0));
        gfxSetQuadCorner2Pos(0.0f, 0.0f);
        gfxDrawEnd();
    }
    Alpha(-3.0f);
}
}
