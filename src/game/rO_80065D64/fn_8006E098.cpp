#include "game/names.h"
/* Sprite drawing from the window texture sets, 8006E098..80072ACC (part). */
#include "game/rO_80065D64/types.h"
#pragma auto_inline off

struct Tex {
    u32 d[8];  /* 0 */
    u16 w;     /* 20 */
    u16 h;     /* 22 */
};
struct Color { u8 r, g, b, a; };

extern "C" {
extern void* lbl_804CB580;
extern void* lbl_804CB58C;
extern void tplGetTextureObject(void*, Tex*, u16);
extern u16 fn_80305DF8(Tex*);
extern u16 fn_80305E0C(Tex*);
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
extern void gfxStateLoadTexture(Tex*, int);
extern void gfxDepthAdd(f32);
extern void gfxDrawBegin(int);
extern void gfxSetQuadCorner0(f32, f32, f32, f32);
extern void gfxSetQuadCorner1(f32, f32, f32, f32);
extern void gfxSetQuadRect(f32, f32, f32, f32);
extern Color* textColourGet(u8);
#if TARGET_PC
extern FE10_PROTO void gfxSetColourPacked(fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80080508(a0) gfxSetColourPacked(*(const fe10_rgba*)(a0))  /* FE10_PROTO */
#else
extern void gfxSetColourPacked(Color*);
#endif
extern void gfxSetAlpha(u8);
extern void drawStateQuadFinish(int);
extern void gfxQuadRotateUvBackward(void);
extern void gfxQuadRotateUvForward(void);
extern void gfxDrawEnd(void);
extern void gfxQuadFlipV(void);
extern int widescreenFlagGet(void);
extern void windowFrameDrawMain(int, int, int, int, int, int);
extern void fn_803080DC(int, int, int, int);

static inline void TexLoad(void* set, Tex* t, u16 id) {
    tplGetTextureObject(set, t, id);
    t->w = fn_80305DF8(t);
    t->h = fn_80305E0C(t);
}

#if TARGET_PC
/* host: MWCC returns a struct through a pointer in r3, which this file spells as the first
   parameter; other files declare `Tex frameEdgeSegmentDraw(...)`. On arm64 the result pointer is not
   an argument register (x8): the definitions below are fn_8006E098_out, and frameEdgeSegmentDraw (end of
   file) returns Tex. */
#define fn_8006E098 fn_8006E098_out
#endif
void frameEdgeSegmentDraw(Tex* t, int x, int y, int w, int h, int u0, int v0, int u1, int v1, int color, u8 alpha, u16 id, int flags) {
    TexLoad(lbl_804CB58C, t, id);
    gfxStateBegin();
    gfxStateLoadTexture(t, 0x11);
    gfxStateEnd();
    if (w == -1) {
        w = t->w;
    }
    if (h == -1) {
        h = t->h;
    }
    if (flags & 1) {
        int s = u0;
        u0 = u1;
        u1 = s;
    }
    if (flags & 2) {
        int s = v0;
        v0 = v1;
        v1 = s;
    }
    gfxDrawBegin(2);
    gfxSetQuadCorner0(x, y, u0, v0);
    gfxSetQuadCorner1(x + w, y + h, u1, v1);
    Color c = *textColourGet(color);
    gfxSetColourPacked(&c);
    gfxSetAlpha(alpha);
    drawStateQuadFinish(0);
    if (flags & 4) {
        gfxQuadRotateUvBackward();
    }
    if (flags & 8) {
        gfxQuadRotateUvForward();
    }
    gfxDrawEnd();
}

void cursorArrowDraw(int x, int y) {
#if TARGET_PC   /* mouse pointing (port/rvl-extra/mouse.cpp): where the menu gauntlet points */
    {
        extern f32* drawStateMatrixGet(f32*);
        extern void fe10_mouse_hand(int x, int y, const float* m60);
        fe10_mouse_hand(x, y, drawStateMatrixGet(0));
    }
#endif
    Tex t;
    TexLoad(lbl_804CB580, &t, 0x13);
    gfxStateBegin();
    gfxStateLoadTexture(&t, 0x10);
    gfxStateEnd();
    f32 ox;
    f32 sh;
    f32 sw;
    sw = t.w;
    sh = t.h;
    ox = 0.0f;
    if (widescreenFlagGet()) {
        sw *= 0.7638191f;
        ox = (f32)t.w - sw;
    }
    gfxDrawBegin(1);
    gfxSetQuadRect((f32)(x - 0x20) + ox, y + 0xC, sw, sh);
    gfxDrawEnd();
}

void frameCornerDrawA(int x, int y, int f) {
    Tex t;
    TexLoad(lbl_804CB58C, &t, 0x39);
    gfxStateBegin();
    gfxStateLoadTexture(&t, 0x10);
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetQuadRect(x, y, t.w, t.h);
    if (f == 0) {
        gfxQuadFlipV();
    }
    gfxDrawEnd();
}

void frameCornerDrawB(int x, int y, int f) {
    Tex t;
    TexLoad(lbl_804CB58C, &t, 0x3A);
    gfxStateBegin();
    gfxStateLoadTexture(&t, 0x10);
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetQuadRect(x, y, t.w, t.h);
    if (f == 0) {
        gfxQuadFlipV();
    }
    gfxDrawEnd();
}

void windowFrameDrawThunk(int a, int b, int c, int d, int e) {
    switch (e) {
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        e = 0;
    }
    windowFrameDrawMain(a, b, c, d, e, 0);
}

void scissorLeftPaneSet(int a, int b) {
    fn_803080DC(b - 0x5D, 0, 0xBA, 0x1E0);
}

u16 captionPlateDraw(int x, int y) {
    Tex copy;
    Tex ret;
    Tex t1;
    Tex t0;
    int h;
    int w;
    gfxStateBegin();
    gfxDepthAdd(1.0f);
    gfxStateEnd();
    TexLoad(lbl_804CB58C, &t0, 0x18);
    h = t0.h;
    w = t0.w;
    TexLoad(lbl_804CB58C, &t1, 0x18);
    gfxStateBegin();
    gfxStateLoadTexture(&t1, 0x11);
    gfxStateEnd();
    if (w == -1) {
        w = t1.w;
    }
    if (h == -1) {
        h = t1.h;
    }
    frameEdgeSegmentDraw(&ret, x, y, w, h, 0, 0, t1.w, t1.h, 1, 0xFF, 0x18, 0);
    copy = ret;
    gfxStateBegin();
    gfxDepthAdd(-1.0f);
    gfxStateEnd();
    return copy.w;
}

u16 highlightPlateDraw(int x, int y, int w, int h) {
    Tex copy;
    Tex ret;
    Tex t;
    gfxStateBegin();
    gfxDepthAdd(1.0f);
    gfxStateEnd();
    TexLoad(lbl_804CB58C, &t, 0x18);
    gfxStateBegin();
    gfxStateLoadTexture(&t, 0x11);
    gfxStateEnd();
    if (w == -1) {
        w = t.w;
    }
    if (h == -1) {
        h = t.h;
    }
    frameEdgeSegmentDraw(&ret, x, y, w, h, 0, 0, t.w, t.h, 1, 0xFF, 0x18, 0);
    copy = ret;
    gfxStateBegin();
    gfxDepthAdd(-1.0f);
    gfxStateEnd();
    return copy.w;
}
u16 captionPlateDrawAlt(int x, int y) {
    Tex copy;
    Tex ret;
    Tex t1;
    Tex t0;
    int h;
    int w;
    gfxStateBegin();
    gfxDepthAdd(1.0f);
    gfxStateEnd();
    TexLoad(lbl_804CB58C, &t0, 0x19);
    h = t0.h;
    w = t0.w;
    TexLoad(lbl_804CB58C, &t1, 0x19);
    gfxStateBegin();
    gfxStateLoadTexture(&t1, 0x11);
    gfxStateEnd();
    if (w == -1) {
        w = t1.w;
    }
    if (h == -1) {
        h = t1.h;
    }
    frameEdgeSegmentDraw(&ret, x, y, w, h, 0, 0, t1.w, t1.h, 1, 0xFF, 0x19, 0);
    copy = ret;
    gfxStateBegin();
    gfxDepthAdd(-1.0f);
    gfxStateEnd();
    return copy.w;
}


extern void windowFrameBackingDraw(int, f32, f32, f32, f32);
extern void windowFrameEdgesDraw(f32, f32, f32, f32);
extern void windowFrameDrawFull(f32, f32, f32, f32);

void sysMessWinPanelFrameDraw(f32 a, f32 b, f32 c, f32 d, int color) {
    windowFrameBackingDraw(color, a, b, c, d);
    gfxStateBegin();
    gfxDepthAdd(-1.0f);
    gfxStateEnd();
    windowFrameEdgesDraw(a, b, c, d);
    gfxStateBegin();
    gfxDepthAdd(1.0f);
    gfxStateEnd();
}

void windowFrameDrawAlt(f32 a, f32 b, f32 c, f32 d, int color) {
    windowFrameBackingDraw(color, a, b, c, d);
    gfxStateBegin();
    gfxDepthAdd(-1.0f);
    gfxStateEnd();
    windowFrameDrawFull(a, b, c, d);
    gfxStateBegin();
    gfxDepthAdd(1.0f);
    gfxStateEnd();
}
}
#if TARGET_PC
#undef fn_8006E098
extern "C" Tex frameEdgeSegmentDraw(int x, int y, int w, int h, int u0, int v0, int u1, int v1, int color, u8 alpha, u16 id, int flags) {
    Tex t;
    fn_8006E098_out(&t, x, y, w, h, u0, v0, u1, v1, color, alpha, id, flags);
    return t;
}
#endif
