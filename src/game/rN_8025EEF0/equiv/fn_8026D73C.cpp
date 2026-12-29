#include "game/names.h"
/* symcheck: r21 review, flag was an artefact. soundRoomDraw: (a) 3 blocks: stale r8 before tplEntryQuadDraw (reads r3-r7,
   f1-f8). See docs/SCHED_REVIEW.md. */
/* r20: `sched` (check_regs.py). Wip draft with three real fixes:
   - scrollbarSetScrollRow takes an int and scrollbarSetAlpha a u8 (the draft had them the other way round, so the scroll position
     28.0f * m148 was cut to 8 bits and the alpha was not);
   - the eight gradient colours were placeholders (all FFFFFFFF); they now hold the bytes of lbl_804D04E8+8..+0x27
     (k23 +8 3C3C3CFF, k22 +0xC 000000FF, k21 +0x10 3C3C3CFF, k20 +0x14 000000FF, k33..k30 +0x18..+0x24 000000FF);
     k1a/k1b are +0 FFFFFFFF and +4 FFFFFF00.
   Moved instructions (dd.py -u): in the song row loop, `mr r5`, two `addi` and one `lha` before the first text call;
   in the cursor sprite block before tplEntryQuadDraw, `lfs`/`fmr` of 0.0f, `li r4/r6/r7`, `addi r5`, two `xoris` and one
   `subi`. The conversion slots 0x100..0x10C are written and read in the same order in both versions. */
/* Random-order list (lbl_804CC044): draw */
#pragma inline_max_size(4000)
#pragma inline_max_total_size(30000)
#include "game/rN_8025EEF0/prim2d.h"

struct GXC { u8 r, g, b, a; };


#if TARGET_PC
struct ListSt {
    FE10_P32(void) tex;
    FE10_P32(void) tex2;
    u8 pad8[8];
    int n;
    u8 pad14[4];
    FE10_P32(u8) items;
    u8 pad1C[0xC];
    int cur;
    u8 pad2C[0x14];
    s16 alpha;
    u8 pad42[2];
    FE10_P32(void) bar;
    char txt1[0x80];
    char txt2[0x80];
    f32 m148;
    u8 pad14C[8];
    s16 cx, cy;
    u8 pad158[0xA];
    s16 x, y, w, h;
    s16 tx, ty;
    s16 m16E;
};
#else
struct ListSt {
    void* tex;
    void* tex2;
    u8 pad8[8];
    int n;
    u8 pad14[4];
    u8* items;
    u8 pad1C[0xC];
    int cur;
    u8 pad2C[0x14];
    s16 alpha;
    u8 pad42[2];
    void* bar;
    char txt1[0x80];
    char txt2[0x80];
    f32 m148;
    u8 pad14C[8];
    s16 cx, cy;
    u8 pad158[0xA];
    s16 x, y, w, h;
    s16 tx, ty;
    s16 m16E;
};
#endif
struct Rect16 { s16 x, y, w, h; };

extern "C" {

extern ListSt* lbl_804CC044;
extern s8 lbl_804CC048;
extern s8 lbl_804CC058;
extern Rect16 lbl_804CC050;
extern Rect16 lbl_804CC060;
extern char lbl_8037340C[];
void soundRoomScissorSetRect(void* p, void* arg);
void gfxSetRgbScale(int a);
void gfxDepthAdd(f32 v);
#if TARGET_PC
FE10_PROTO void gfxSetStateCallback(ptr32<const void>, ptr32<const void>);
#else
void gfxSetStateCallback(void* f, void* a);
#endif
void gfxClearStateCallback(void);
u16** tplGetEntry(void* tex, int i);
u8* textColourGet(int i);
#if TARGET_PC   /* the definition (rF fn_801BC88C.cpp) takes the colour by value; EABI passed it by address */
#ifndef FE10_BC88C_BYVAL
#define FE10_BC88C_BYVAL
FE10_PROTO void tplEntryQuadDraw(f32 x, f32 y, f32 x2, f32 y2, f32 a, f32 b, f32 w, f32 h, void* tex, int i, GXC c, int d, int e);
#define fn_801BC88C(x, y, x2, y2, a, b, w, h, tex, i, c, d, e) tplEntryQuadDraw(x, y, x2, y2, a, b, w, h, tex, i, *(const GXC*)(c), d, e)  /* FE10_PROTO */
#endif
#else
void tplEntryQuadDraw(f32 x, f32 y, f32 x2, f32 y2, f32 a, f32 b, f32 w, f32 h, void* tex, int i, GXC* c, int d, int e);
#endif
void gfxDepthAddInState(f32 v);
void gfxSelectScreenMatrix(void);
void gfxSetQuadRect(f32 a, f32 b, f32 c, f32 d);
void gfxSetQuadUvRect(f32 a, f32 b, f32 c, f32 d);
void gfxSetQuadCorner0(f32 a, f32 b, f32 c, f32 d);
void gfxSetQuadCorner1(f32 a, f32 b, f32 c, f32 d);
void gfxQuadFlipU(void);
#if TARGET_PC
FE10_PROTO void gfxSetVertexColours(fe10_rgba, fe10_rgba, fe10_rgba, fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80080940(a0, a1, a2, a3) gfxSetVertexColours(*(const fe10_rgba*)(a0), *(const fe10_rgba*)(a1), *(const fe10_rgba*)(a2), *(const fe10_rgba*)(a3))  /* FE10_PROTO */
#else
void gfxSetVertexColours(GXC* a, GXC* b, GXC* c, GXC* d);
#endif
int textWidthEscaped(const char* s, int a, f32 v);
void textDrawFormattedSized(int x, int y, int a, int b, int c, f32 s, f32 t, const char* f, ...);
char* strcpy(char* a, const char* b);
char* fn_80291110(char* a, const char* b);
void windowFrameDrawFull(f32 a, f32 b, f32 c, f32 d);
s16 soundCueIdFromName(const char* s);
int saveSystemTestUnlockBit(void* s, int a);
void captionLabelDraw(int a, int b, int c, int d, int e, int f, int g);
void cursorArrowBounceDraw(int x, int y, int a);
const char* controlGlyphX(void);
const char* controlGlyphZ(void);
const char* controlGlyphA(void);
const char* controlGlyphB(void);
const char* controlGlyphPlus(void);
void textDrawWithShadowThunk(const char* s, int a, int b, int c);
void scrollbarSetRect(void* p, int a, int b, int c);
void scrollbarSetScrollRow(void* p, int a);
void scrollbarSetAlpha(void* p, u8 a);
void scrollGaugeDraw(void* p);

static GXC k1a = {0xFF, 0xFF, 0xFF, 0xFF};
static GXC k1b = {0xFF, 0xFF, 0xFF, 0x00};
static const GXC k20 = {0x00, 0x00, 0x00, 0xFF};
static const GXC k21 = {0x3C, 0x3C, 0x3C, 0xFF};
static const GXC k22 = {0x00, 0x00, 0x00, 0xFF};
static const GXC k23 = {0x3C, 0x3C, 0x3C, 0xFF};
static const GXC k30 = {0x00, 0x00, 0x00, 0xFF};
static const GXC k31 = {0x00, 0x00, 0x00, 0xFF};
static const GXC k32 = {0x00, 0x00, 0x00, 0xFF};
static const GXC k33 = {0x00, 0x00, 0x00, 0xFF};

static inline GXC rc(const GXC& s) { GXC r = s; return r; }
static inline void spr1(int i, f32 x, f32 y, f32 w, f32 h, const char* mode) {
    GXC a; GXC t;
    const u8* p = textColourGet(1);
    u16* d;
    t.r = p[0]; t.g = p[1]; t.b = p[2]; t.a = 0xFF;
    d = *tplGetEntry(lbl_804CC044->tex, i);
    {
        f32 tw = d[1];
        f32 th = d[0];
        *(u32*)&a = *(u32*)&t;
        tplEntryQuadDraw(x, y, x + w, y + h, 0.0f, 0.0f, tw, th, lbl_804CC044->tex, i, &a, 0x11, 0);
    }
}
static inline void spr2(int i, f32 x, f32 y, f32 w, f32 h, const char* mode) {
    GXC t; GXC a;
    const u8* p = textColourGet(1);
    u16* d;
    t.r = p[0]; t.g = p[1]; t.b = p[2]; t.a = 0xFF;
    d = *tplGetEntry(lbl_804CC044->tex, i);
    {
        f32 tw = d[1];
        f32 th = d[0];
        *(u32*)&a = *(u32*)&t;
        tplEntryQuadDraw(x, y, x + w, y + h, 0.0f, 0.0f, tw, th, lbl_804CC044->tex, i, &a, 0x11, 0);
    }
}
static inline void sprA(int i, f32 x, f32 y) {
    u16* d = *tplGetEntry(lbl_804CC044->tex, i);
    f32 w = d[1];
    f32 h = d[0];
    spr1(i, x, y, w, h, 0);
}
static inline void spr3(int i, int x, int y, f32 w, f32 h) {
    GXC a; GXC t;
    const u8* p = textColourGet(1);
    u16* d;
    t.r = p[0]; t.g = p[1]; t.b = p[2]; t.a = 0xFF;
    d = *tplGetEntry(lbl_804CC044->tex, i);
    {
        f32 tw = d[1]; f32 th = d[0];
        *(u32*)&a = *(u32*)&t;
        tplEntryQuadDraw(x, y, (f32)x + w, (f32)y + h, 0.0f, 0.0f, tw, th, lbl_804CC044->tex, i, &a, 0x11, 0);
    }
}
static inline void spr4(int i, int x, int y, f32 w, f32 h) {
    GXC t; GXC a;
    const u8* p = textColourGet(1);
    u16* d;
    t.r = p[0]; t.g = p[1]; t.b = p[2]; t.a = 0xFF;
    d = *tplGetEntry(lbl_804CC044->tex, i);
    {
        f32 tw = d[1]; f32 th = d[0];
        *(u32*)&a = *(u32*)&t;
        tplEntryQuadDraw(x, y, (f32)x + w, (f32)y + h, 0.0f, 0.0f, tw, th, lbl_804CC044->tex, i, &a, 0x11, 0);
    }
}
static inline void sprI(int i, int x, int y) {
    u16* d = *tplGetEntry(lbl_804CC044->tex, i);
    f32 w = d[1];
    f32 h = d[0];
    spr3(i, x, y, w, h);
}
static inline void sprJ(int i, int x, int y, f32 w, f32 h) { spr4(i, x, y, w, h); }
static inline void sprW(int i, f32 x, f32 y, f32 w, f32 h) { spr2(i, x, y, w, h, 0); }
static inline void rset(Rect16* r, s16 x, s16 y, s16 w, s16 h) { r->x = x; r->y = y; r->w = w; r->h = h; }
static inline void dep(f32 v) {
    gfxStateBegin();
    gfxDepthAdd(v);
    gfxStateEnd();
}
static inline void grad(GXC d, GXC c, GXC b, GXC a) { gfxSetVertexColours(&d, &c, &b, &a); }

static inline void sprB(int i, f32 x, f32 y) {
    sprA(i, x, y);
}

void soundRoomDraw(void) {
    char buf[0x60];
/*P*/
    const char* S2;
    const char* S;
    const char* a1;
    const char* a2;
    const char* b1;
    const char* b2;
    const char* c1;
    const char* c2;
    const char* d1;
    const char* d2;
    const char* e1;
    const char* e2;
    const char* f1;
    const char* f2;
    const char* g1;
    const char* g2;
    const char* h1;
    const char* h2;
    const char* k1;
    const char* k2;
    int i;
    int bx;
    void* save;
    int fl;
    int idx;
    const char* m0;
    int q;
    int yy;
/*E*/
    if (lbl_804CC048 == 0) lbl_804CC048 = 1;
    if (lbl_804CC058 == 0) lbl_804CC058 = 1;
    save = saveSystemBlockAddress();
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 950.0f, 1.0f);
    gfxSetAlphaScale(0xFF);
    gfxSetRgbScale(0x50);
    gfxStateEnd();
    sprA(0, 0.0f, 0.0f);
    if (lbl_804CC044->tex2 != 0) {
        GXC ca = rc(k1a);
        GXC cb = rc(k1b);
        gfxStateBegin();
        transformSetTranslateScale(0.0f, 0.0f, 200.0f, 1.0f);
        gfxSetAlphaScale(0xFF);
        gfxStateLoadSheetTexture(lbl_804CC044->tex2, 0, 0x11);
        gfxStateEnd();
        gfxDrawBegin(1);
        gfxSetQuadRect(0.0f, 0.0f, 72.0f, 448.0f);
        gfxSetQuadUvRect(0.0f, 0.0f, 72.0f, 448.0f);
        gfxDrawEnd();
        gfxDrawBegin(3);
        gfxSetQuadRect(72.0f, 0.0f, 20.0f, 448.0f);
        gfxSetQuadUvRect(72.0f, 0.0f, 20.0f, 448.0f);
        drawStateQuadFinish(0);
        grad(ca, cb, ca, cb);
        gfxDrawEnd();
        gfxDrawBegin(3);
        gfxSetQuadRect(516.0f, 0.0f, 20.0f, 448.0f);
        gfxSetQuadUvRect(72.0f, 0.0f, 20.0f, 448.0f);
        gfxQuadFlipU();
        drawStateQuadFinish(0);
        grad(cb, ca, cb, ca);
        gfxDrawEnd();
        gfxDrawBegin(1);
        gfxSetQuadRect(536.0f, 0.0f, 72.0f, 448.0f);
        gfxSetQuadUvRect(0.0f, 0.0f, 72.0f, 448.0f);
        gfxQuadFlipU();
        gfxDrawEnd();
    }
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 100.0f, 1.0f);
    gfxSetAlphaScale((u8)lbl_804CC044->alpha);
    gfxSetRgbScale(0x80);
    gfxStateEnd();
    gfxStateBegin();
    gfxStateLoadTexture(0, 0x12);
    gfxStateEnd();
    gfxDrawBegin(3);
    gfxSetQuadCorner0(0.0f, 0.0f, 0.0f, 0.0f);
    gfxSetQuadCorner1(608.0f, 62.0f, 0.0f, 0.0f);
    grad(k23, k22, k21, k20);
    drawStateQuadFinish(0);
    gfxDrawEnd();
    gfxDrawBegin(3);
    gfxSetQuadCorner0(0.0f, 388.0f, 0.0f, 0.0f);
    gfxSetQuadCorner1(608.0f, 448.0f, 0.0f, 0.0f);
    grad(k33, k32, k31, k30);
    drawStateQuadFinish(0);
    gfxDrawEnd();
    gfxDepthAddInState(-1.0f);
    sprA(2, 0.0f, 62.0f);
    gfxDepthAddInState(-1.0f);
    {
        m0 = messageTextResolve(lbl_8037340C);
        gfxSelectScreenMatrix();
        textDrawFormattedSized((s16)(0x130 - textWidthEscaped(m0, -1, 0.8f) / 2), 0x43, 0x3E, 0, 0, 0.8f, 0.0f, m0);
    }
    sprA(1, 17.0f, 14.0f);
    gfxDepthAddInState(2.0f);
    gfxDepthAddInState(-2.0f);
    gfxStateBegin();
    gfxSetAlphaScale((u8)(lbl_804CC044->alpha * lbl_804CC044->m16E / 0xFF));
    gfxStateEnd();
    rset(&lbl_804CC050, lbl_804CC044->tx, lbl_804CC044->ty, 0x170, lbl_804CC044->y - lbl_804CC044->ty);
    gfxStateBegin();
    gfxSetStateCallback(soundRoomScissorSetRect, &lbl_804CC050);
    gfxStateEnd();
    {
        f32 y0 = lbl_804CC044->ty;
        f32 x0 = lbl_804CC044->tx;
        sprA(3, x0, y0);
    }
    if (lbl_804CC044->cur != -1) {
        s16 x;
        s16 y;
        gfxDepthAddInState(-1.0f);
        strcpy(buf, lbl_8037340C + 0x10);
#if TARGET_PC
        fn_80291110(buf, ((const char*)fe10_p32(*(u32*)(lbl_804CC044->items + lbl_804CC044->cur * 8))));
#else
        fn_80291110(buf, *(const char**)(lbl_804CC044->items + lbl_804CC044->cur * 8));
#endif
        gfxSelectScreenMatrix();
        x = lbl_804CC044->tx + 0x16;
        y = lbl_804CC044->ty + 4;
        textDrawFormattedSized(x, y, 1, 1, 0, 1.0f, 0.0f, lbl_8037340C + 0x15, lbl_804CC044->cur + 1);
        textDrawFormattedSized((s16)(x + 0x24), y, 1, 1, 0, 1.0f, 0.0f, messageTextResolve(buf));
        gfxDepthAddInState(1.0f);
    }
    gfxStateBegin();
    gfxClearStateCallback();
    gfxStateEnd();
    gfxDepthAddInState(2.0f);
    gfxStateBegin();
    gfxSetAlphaScale((u8)lbl_804CC044->alpha);
    gfxStateEnd();
    {
        f32 h1 = lbl_804CC044->h - 6;
        f32 w1 = lbl_804CC044->w - 6;
        f32 y1 = lbl_804CC044->y + 3;
        f32 x1 = lbl_804CC044->x + 3;
        sprW(4, x1, y1, w1, h1);
    }
    gfxDepthAddInState(-1.0f);
    windowFrameDrawFull(lbl_804CC044->x, lbl_804CC044->y, lbl_804CC044->w, lbl_804CC044->h);
    gfxDepthAddInState(-1.0f);
    rset(&lbl_804CC060, lbl_804CC044->x + 8, lbl_804CC044->y + 0xE, lbl_804CC044->w - 0x28, lbl_804CC044->h - 0x1C);
    gfxStateBegin();
    gfxSetStateCallback(soundRoomScissorSetRect, &lbl_804CC060);
    gfxStateEnd();
    gfxSelectScreenMatrix();
    S2 = lbl_8037340C;
    for (i = 0; i < 9; i++) {
        idx = i + (int)lbl_804CC044->m148 - 1;
        if (idx >= 0 && idx < lbl_804CC044->n) {
            f32 fr = lbl_804CC044->m148 - (f32)(int)lbl_804CC044->m148;
            q = idx * 8;
#if TARGET_PC
            if (saveSystemTestUnlockBit(save, soundCueIdFromName(((const char*)fe10_p32(*(u32*)(lbl_804CC044->items + q))))))
#else
            if (saveSystemTestUnlockBit(save, soundCueIdFromName(*(const char**)(lbl_804CC044->items + q))))
#endif
            {
                fl = 1;
                strcpy(buf, S2 + 0x10);
#if TARGET_PC
                fn_80291110(buf, ((const char*)fe10_p32(*(u32*)(lbl_804CC044->items + q))));
#else
                fn_80291110(buf, *(const char**)(lbl_804CC044->items + q));
#endif
            } else {
                fl = 0;
                strcpy(buf, S2 + 0x1A);
            }
            bx = (s16)(lbl_804CC044->x + 0x1C);
            yy = (int)(28.0f * ((f32)i - fr) + (f32)(lbl_804CC044->y - 0xE));
            textDrawFormattedSized(bx, (s16)yy, fl, 1, 0, 1.0f, 0.0f, S2 + 0x15, idx + 1);
            textDrawFormattedSized((s16)(bx + 0x24), (s16)yy, fl, 1, 0, 1.0f, 0.0f, messageTextResolve(buf));
            gfxDepthAddInState(1.0f);
            sprI(5, bx - 8, (s16)yy + 0x14);
            sprJ(6, bx - 5, (s16)yy + 0x14, 330.0f, 8.0f);
            sprI(7, bx + 0x145, (s16)yy + 0x14);
            gfxDepthAddInState(-1.0f);
        }
    }
    gfxStateBegin();
    gfxClearStateCallback();
    gfxStateEnd();
    gfxDepthAddInState(2.0f);
    gfxDepthAddInState(-1.0f);
    captionLabelDraw(lbl_804CC044->cx + 0xA8, lbl_804CC044->cy + 0xC, 0x164, 0x17, 0x19, 100, 1);
    gfxDepthAddInState(-4.0f);
    cursorArrowBounceDraw(lbl_804CC044->cx, lbl_804CC044->cy, 1);
    gfxDepthAddInState(5.0f);
    S = lbl_8037340C;
    {
        a1 = messageTextResolve(S + 0x5F);
        b1 = controlGlyphX();
        c1 = messageTextResolve(S + 0x57);
        d1 = controlGlyphZ();
        e1 = messageTextResolve(S + 0x4E);
        f1 = controlGlyphA();
        g1 = messageTextResolve(S + 0x46);
        h1 = controlGlyphB();
        k1 = messageTextResolve(S + 0x3B);
        fn_80290DDC(lbl_804CC044->txt1, S + 0x22, controlGlyphPlus(), k1, h1, g1, f1, e1, d1, c1, b1, a1);
    }
    {
        a2 = messageTextResolve(S + 0x5F);
        b2 = controlGlyphX();
        c2 = messageTextResolve(S + 0x57);
        d2 = controlGlyphZ();
        e2 = messageTextResolve(S + 0x4E);
        f2 = controlGlyphA();
        g2 = messageTextResolve(S + 0x68);
        h2 = controlGlyphB();
        k2 = messageTextResolve(S + 0x3B);
        fn_80290DDC(lbl_804CC044->txt2, S + 0x22, controlGlyphPlus(), k2, h2, g2, f2, e2, d2, c2, b2, a2);
    }
    if (lbl_804CC044->cur == -1) {
        textDrawWithShadowThunk(lbl_804CC044->txt1, 0xFF, 0, 0);
    } else {
        textDrawWithShadowThunk(lbl_804CC044->txt2, 0xFF, 0, 0);
    }
    scrollbarSetRect(lbl_804CC044->bar, lbl_804CC044->x + lbl_804CC044->w - 0x1E, lbl_804CC044->y + 0xC, lbl_804CC044->h - 0x18);
    scrollbarSetScrollRow(lbl_804CC044->bar, 28.0f * lbl_804CC044->m148);
    scrollbarSetAlpha(lbl_804CC044->bar, lbl_804CC044->alpha);
    scrollGaugeDraw(lbl_804CC044->bar);
    gfxStateBegin();
    gfxSetAlphaScale(0xFF);
    gfxStateEnd();
}

}
