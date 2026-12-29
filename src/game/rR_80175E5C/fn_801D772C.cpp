#include "game/names.h"
/* Window parts built from the sheet sprite primitives. The primitives are declared here
   with s16 and u16 arguments, which is what the callers extend to; the definitions in
   fn_801D60D0.cpp take int. */
#include "game/rR_80175E5C/types.h"
#include "game/rR_80175E5C/rects.h"

extern "C" {
extern u8 lbl_8041EF60[0x20];
extern u8 lbl_8041EF80[0x20];
void spriteQuadDrawRect(s16 x, s16 y, s16 w, s16 h, u16 fl, Rect* src, int flip);
void spriteQuadDrawRectAlt(s16 x, s16 y, s16 w, s16 h, u16 fl, Rect* src, int flip);
void frameQuadDrawStyled(s16 x, s16 y, s16 w, s16 h, u16 fl, const Color& c, int flip);
void frameBandDrawTop(s16 x, s16 y, u16 fl, Rect* src, const Color& c, int flip);
void frameBandDrawTall(s16 x, s16 y, u16 fl, Rect* src, const Color* c, int flip);
void spriteQuadDrawTinted(s16 x, s16 y, s16 w, s16 h, u16 fl, Rect* src, const Color& c, int flip);
void spriteQuadDrawTintedSheet2(s16 x, s16 y, s16 w, s16 h, u16 fl, Rect* src, const Color& c, int flip);
void tintedFrameQuadDrawSheet(s16 x, s16 y, s16 w, s16 h, u16 fl, Rect* src, const Color& c, int flip);
void tintedIconQuadDrawPalette(s16 x, s16 y, s16 w, s16 h, u16 fl, Rect* src, const Color& c, int flip);
void panelBorderCornersDraw(s16 x, s16 y, s16 w, s16 h, u16 fl, const Color& c);


extern void* lbl_804CBDF8;

#define SPR(i) tplGetTextureObject(lbl_804CBDF8, lbl_8041EF60, i)
#define SPRB(i) tplGetTextureObject(lbl_804CBE08, lbl_8041EF60, i)
static inline void Alpha(f32 v) { gfxStateBegin(); gfxDepthAdd(v); gfxStateEnd(); }

#define ONE(name, idx, rect) \
void name(s16 x, s16 y, u16 fl) { \
    SPR(idx); \
    spriteQuadDrawRect(x, y, RW(rect), RH(rect), fl, &rect, 0); \
}
ONE(panelPairRuleBarDraw, 0x22, lbl_804CBB40)
ONE(menuListRowRuleDraw, 9, lbl_804CBAD8)
ONE(outfitOwnerPanelRuleDraw, 0x2E, lbl_804CBBA0)
ONE(convoyCaptionPanelRuleDraw, 0x2F, lbl_804CBBA8)
ONE(askWindowRuleDraw, 0x30, lbl_804CBBB0)
ONE(askWindowAltRuleDraw, 0x31, lbl_804CBBB8)
ONE(shopTextPanelRuleDraw, 0x20, lbl_804CBB28)
ONE(shopPanelFrameDraw, 0x21, lbl_804CBB38)
ONE(unitListFrameDraw, 0x25, lbl_804CBB58)
ONE(unitInfoCardFrameDraw, 0x4D, lbl_804CBC98)
ONE(forgeCaptionRuleDraw, 0x4F, lbl_804CBCA8)
ONE(forgeCaptionRuleAltDraw, 0x50, lbl_804CBCB0)
ONE(forgeCoinFrameDraw, 0x7E, lbl_804CBD70)
ONE(eduSkillFrameDraw, 0x7E, lbl_804CBD70)

#pragma use_lmw_stmw on


#pragma use_lmw_stmw off
void windowFrameThreePartDraw(s16 x, s16 y, s16 w, u16 fl) {
    SPR(0x1A);
    spriteQuadDrawRect(x, y, RW(lbl_804CBAF8), RH(lbl_804CBAF8), fl, &lbl_804CBAF8, 2);
    spriteQuadDrawRect(x + (w - RW(lbl_804CBAF8)), y, RW(lbl_804CBAF8), RH(lbl_804CBAF8), fl, &lbl_804CBAF8, 0);
    s16 cw = RW(lbl_804CBAF8);
    SPR(0x19);
    int nw = w - cw * 2;
    int nx = x + cw;
    spriteQuadDrawRectAlt(nx, y, nw, RH(lbl_804CBAF0), fl, &lbl_804CBAF0, 0);
    Alpha(1.0f);
    frameQuadDrawStyled(nx, y + RH(lbl_804CBAF0), nw, RH(lbl_804CBAF8) - RH(lbl_804CBAF0), fl, Color(0x2F, 0x25, 0x24, 0xB3), 0);
    Alpha(-1.0f);
}

void scrollListBorderFrameDraw(s16 x, s16 y, s16 w, u16 fl) {
    Alpha(0.1f);
    SPR(0x1B);
    spriteQuadDrawRect(x - RW(lbl_804CBB00) + 4, y, RW(lbl_804CBB00), RH(lbl_804CBB00), fl, &lbl_804CBB00, 0);
    SPR(0x1C);
    spriteQuadDrawRect(x + w - 4, y, RW(lbl_804CBB08), RH(lbl_804CBB08), fl, &lbl_804CBB08, 0);
    Alpha(-0.1f);
    SPR(0x19);
    spriteQuadDrawRectAlt(x, y, w, RH(lbl_804CBAF0), fl, &lbl_804CBAF0, 0);
    spriteQuadDrawRectAlt(x, y + RH(lbl_804CBB00) - RH(lbl_804CBAF0), w, RH(lbl_804CBAF0), fl, &lbl_804CBAF0, 0);
    Alpha(3.0f);
    SPR(0x1D);
    spriteQuadDrawRectAlt(x, y, w, RH(lbl_804CBB00), fl, &lbl_804CBB10, 0);
    Alpha(-3.0f);
}

void scrollListFramePiecesDraw(s16 x, s16 y, s16 w, u16 fl) {
    Alpha(0.1f);
    SPR(0x2A);
    spriteQuadDrawRect(x - RW(lbl_804CBB80) + 4, y, RW(lbl_804CBB80), RH(lbl_804CBB80), fl, &lbl_804CBB80, 0);
    SPR(0x2B);
    spriteQuadDrawRect(x + w - 4, y, RW(lbl_804CBB88), RH(lbl_804CBB88), fl, &lbl_804CBB88, 0);
    Alpha(-0.1f);
    SPR(0x19);
    spriteQuadDrawRectAlt(x, y, w, RH(lbl_804CBAF0), fl, &lbl_804CBAF0, 0);
    spriteQuadDrawRectAlt(x, y + RH(lbl_804CBB80) - RH(lbl_804CBAF0), w, RH(lbl_804CBAF0), fl, &lbl_804CBAF0, 0);
    Alpha(3.0f);
    SPR(0x2C);
    spriteQuadDrawRectAlt(x, y, w, RH(lbl_804CBB80), fl, &lbl_804CBB90, 0);
    Alpha(-3.0f);
}

void shopRowsFrameDraw(s16 x, s16 y, s16 w, u16 fl) {
    Alpha(0.1f);
    SPR(0x3E);
    spriteQuadDrawRect(x - RW(lbl_804CBC20) + 4, y, RW(lbl_804CBC20), RH(lbl_804CBC20), fl, &lbl_804CBC20, 0);
    SPR(0x3F);
    spriteQuadDrawRect(x + w - 4, y, RW(lbl_804CBC28), RH(lbl_804CBC28), fl, &lbl_804CBC28, 0);
    Alpha(-0.1f);
    SPR(0x41);
    spriteQuadDrawRectAlt(x, y, w, RH(lbl_804CBC38), fl, &lbl_804CBC38, 0);
    spriteQuadDrawRectAlt(x, y + RH(lbl_804CBC20) - RH(lbl_804CBC38), w, RH(lbl_804CBC38), fl, &lbl_804CBC38, 0);
    Alpha(3.0f);
    SPR(0x40);
    spriteQuadDrawRectAlt(x, y, w, RH(lbl_804CBC20), fl, &lbl_804CBC30, 0);
    Alpha(-3.0f);
}

void scrollListRowFrameDraw(s16 x, s16 y, s16 w, u16 fl) {
    Alpha(0.2f);
    SPR(0x1E);
    spriteQuadDrawRect(x, y, RW(lbl_804CBB18), RH(lbl_804CBB18), fl, &lbl_804CBB18, 0);
    spriteQuadDrawRect(x + (w - RW(lbl_804CBB18)), y, RW(lbl_804CBB18), RH(lbl_804CBB18), fl, &lbl_804CBB18, 3);
    SPR(0x1F);
    spriteQuadDrawRectAlt(x + RW(lbl_804CBB18), y, w - RW(lbl_804CBB18) * 2, RH(lbl_804CBB20), fl, &lbl_804CBB20, 0);
    Alpha(-0.2f);
}

#pragma use_lmw_stmw on
#define WAVE(name, a, b, ra, rb) \
void name(s16 x, s16 y, u16 fl) { \
    s16 rem = 0x260 - x; \
    SPR(a); \
    spriteQuadDrawRect(x, y, RW(ra), RH(ra), fl, &ra, 0); \
    spriteQuadDrawRect(x, y + RH(ra), RW(ra), RH(ra), fl, &ra, 2); \
    s16 w = RW(ra); \
    if (rem > w) { \
        SPR(b); \
        int nr = rem - w; \
        int nx = x + w; \
        spriteQuadDrawRectAlt(nx, y, nr, RH(rb), fl, &rb, 0); \
        spriteQuadDrawRectAlt(nx, y + RH(rb), nr, RH(rb), fl, &rb, 2); \
    } \
}
WAVE(uiLabelWindowRuleDraw, 0x26, 0x27, lbl_804CBB60, lbl_804CBB68)
WAVE(uiLabelWindowAltRuleDraw, 0x28, 0x29, lbl_804CBB70, lbl_804CBB78)

void supportPartnerFaceRuleDraw(s16 x, s16 y, u16 fl) {
    Alpha(-1.0f);
    SPR(0x34);
    spriteQuadDrawRect(x, y, RW(lbl_804CBBD0), RH(lbl_804CBBD0), fl, &lbl_804CBBD0, 0);
    spriteQuadDrawRect(x, y + RH(lbl_804CBBD0) + RH(lbl_804CBBD8), RW(lbl_804CBBD0), RH(lbl_804CBBD0), fl, &lbl_804CBBD0, 2);
    SPR(0x35);
    spriteQuadDrawRect(x, y + RH(lbl_804CBBD0), RW(lbl_804CBBD8), RH(lbl_804CBBD8), fl, &lbl_804CBBD8, 0);
    spriteQuadDrawRect(x + RW(lbl_804CBBD0) - RW(lbl_804CBBD8), y + RH(lbl_804CBBD0), RW(lbl_804CBBD8), RH(lbl_804CBBD8), fl, &lbl_804CBBD8, 1);
    Alpha(1.0f);
    Alpha(1.0f);
    SPR(0x33);
    int ny = y + 6;
    int nx = x + 6;
    spriteQuadDrawRect(nx, ny, RW(lbl_804CBBC8), RH(lbl_804CBBC8), fl, &lbl_804CBBC8, 0);
    spriteQuadDrawRect(nx + RW(lbl_804CBBC8), ny, RW(lbl_804CBBC8), RH(lbl_804CBBC8), fl, &lbl_804CBBC8, 1);
    Alpha(-1.0f);
}

void windowFrameDrawMain(int, int, int, int, int, int);
int widescreenFlagGet();


void unitStatusStripFrameDraw(s16 x, s16 y, int kind, u16 fl) {
    Rect* r;
    int i;
    switch (kind) {
    case 1: i = 0x38; r = &lbl_804CBBF0; break;
    case 2: i = 0x39; r = &lbl_804CBBF8; break;
    case 3: i = 0x3A; r = &lbl_804CBC00; break;
    }
    SPR(i);
    if (widescreenFlagGet() != 0) {
        s16 w = 0.7638191f * RW(*r);
        spriteQuadDrawRectAlt(x - w, y, w, RH(*r), fl, r, 0);
    } else {
        spriteQuadDrawRect(x - RW(*r), y, RW(*r), RH(*r), fl, r, 0);
    }
}

#pragma use_lmw_stmw on

#pragma use_lmw_stmw off

void windowNinePatchDraw(s16 x, s16 y, s16 w, u16 fl) {
    Alpha(0.1f);
    SPR(0x3E);
    spriteQuadDrawRect(x - RW(lbl_804CBC20) + 4, y, RW(lbl_804CBC20), RH(lbl_804CBC20), fl, &lbl_804CBC20, 0);
    SPR(0x3F);
    spriteQuadDrawRect(x + w - 4, y, RW(lbl_804CBC28), RH(lbl_804CBC28), fl, &lbl_804CBC28, 0);
    Alpha(-0.1f);
    SPR(0x41);
    spriteQuadDrawRectAlt(x, y, w, RH(lbl_804CBC38), fl, &lbl_804CBC38, 0);
    spriteQuadDrawRectAlt(x, y + RH(lbl_804CBC20) - RH(lbl_804CBC38), w, RH(lbl_804CBC38), fl, &lbl_804CBC38, 0);
    Alpha(3.0f);
    SPR(0x40);
    spriteQuadDrawRectAlt(x, y, w, RH(lbl_804CBC20), fl, &lbl_804CBC30, 0);
    Alpha(-3.0f);
    SPR(0x42);
    spriteQuadDrawRectAlt(x + (w - RW(lbl_804CBCA0)) - 4, y, RW(lbl_804CBC40), RH(lbl_804CBC20), fl, &lbl_804CBC40, 0);
    Alpha(2.0f);
    SPR(0x4E);
    spriteQuadDrawRectAlt(x + (w - RW(lbl_804CBCA0)), y + 3, RW(lbl_804CBCA0), RH(lbl_804CBCA0), fl, &lbl_804CBCA0, 0);
    Alpha(-1.0f);
}

void shopItemListFrameDraw(s16 x, s16 y, s16 w, u16 fl) {
    Alpha(0.1f);
    SPR(0x3E);
    spriteQuadDrawRect(x - RW(lbl_804CBC20) + 4, y, RW(lbl_804CBC20), RH(lbl_804CBC20), fl, &lbl_804CBC20, 0);
    SPR(0x3F);
    spriteQuadDrawRect(x + w - 4, y, RW(lbl_804CBC28), RH(lbl_804CBC28), fl, &lbl_804CBC28, 0);
    Alpha(-0.1f);
    SPR(0x41);
    spriteQuadDrawRectAlt(x, y, w, RH(lbl_804CBC38), fl, &lbl_804CBC38, 0);
    spriteQuadDrawRectAlt(x, y + RH(lbl_804CBC20) - RH(lbl_804CBC38), w, RH(lbl_804CBC38), fl, &lbl_804CBC38, 0);
    Alpha(3.0f);
    SPR(0x40);
    spriteQuadDrawRectAlt(x, y, w, RH(lbl_804CBC20), fl, &lbl_804CBC30, 0);
    Alpha(-3.0f);
}


extern void* lbl_804CBE08;

void frameDrawWithBorder(s16 x, s16 y, int sel, u16 fl) {
    Alpha(1.0f);
    SPR(0x4B);
    spriteQuadDrawRect(x, y, RW(lbl_804CBC88), RH(lbl_804CBC88), fl, &lbl_804CBC88, 0);
    Alpha(-1.0f);
    if (sel != 0) {
        s16 w; s16 h; int y0; int x0; int y1; int x1;
        w = RW(lbl_804CBC88);
        h = RH(lbl_804CBC88);
        SPR(0x5F);
        y0 = y - 1;
        x0 = x - 1;
        spriteQuadDrawRect(x0, y0, RW(lbl_804CBCD8), RH(lbl_804CBCD8), fl, &lbl_804CBCD8, 0);
        x1 = x + w;
        spriteQuadDrawRect(x1 - RW(lbl_804CBCD8) + 1, y0, RW(lbl_804CBCD8), RH(lbl_804CBCD8), fl, &lbl_804CBCD8, 1);
        y1 = y + h;
        spriteQuadDrawRect(x0, y1 - RH(lbl_804CBCD8) + 1, RW(lbl_804CBCD8), RH(lbl_804CBCD8), fl, &lbl_804CBCD8, 2);
        spriteQuadDrawRect(x1 - RW(lbl_804CBCD8) + 1, y1 - RH(lbl_804CBCD8) + 1, RW(lbl_804CBCD8), RH(lbl_804CBCD8), fl, &lbl_804CBCD8, 3);
        SPR(0x60);
        spriteQuadDrawRectAlt(x0 + RW(lbl_804CBCD8), y0, w - RW(lbl_804CBCD8) * 2 + 2, RH(lbl_804CBCE0), fl, &lbl_804CBCE0, 0);
        spriteQuadDrawRectAlt(x0 + RW(lbl_804CBCD8), y1 + 1 - RH(lbl_804CBCE0), w - RW(lbl_804CBCD8) * 2 + 2, RH(lbl_804CBCE0), fl, &lbl_804CBCE0, 2);
        SPR(0x61);
        spriteQuadDrawRectAlt(x0, y0 + RH(lbl_804CBCD8), RW(lbl_804CBCE8), h - RH(lbl_804CBCD8) * 2 + 2, fl, &lbl_804CBCE8, 0);
        spriteQuadDrawRectAlt(x1 + 1 - RW(lbl_804CBCE8), y0 + RH(lbl_804CBCD8), RW(lbl_804CBCE8), h - RH(lbl_804CBCD8) * 2 + 2, fl, &lbl_804CBCE8, 1);
    }
}

#pragma use_lmw_stmw on
void unitStatListFrameDraw(s16 x, s16 y, s16 w, s16 h, u16 fl) {
    int y2, x2;
    SPR(0x6E);
    spriteQuadDrawRect(x, y, RW(lbl_804CBD00), RH(lbl_804CBD00), fl, &lbl_804CBD00, 0);
    x2 = x + w;
    spriteQuadDrawRect(x2 - RW(lbl_804CBD00), y, RW(lbl_804CBD00), RH(lbl_804CBD00), fl, &lbl_804CBD00, 1);
    y2 = y + h;
    spriteQuadDrawRect(x, y2 - RH(lbl_804CBD00), RW(lbl_804CBD00), RH(lbl_804CBD00), fl, &lbl_804CBD00, 2);
    spriteQuadDrawRect(x2 - RW(lbl_804CBD00), y2 - RH(lbl_804CBD00), RW(lbl_804CBD00), RH(lbl_804CBD00), fl, &lbl_804CBD00, 3);
    SPR(0x6F);
    spriteQuadDrawRectAlt(x + RW(lbl_804CBD00), y, w - RW(lbl_804CBD00) * 2, RH(lbl_804CBD00), fl, &lbl_804CBD08, 0);
    spriteQuadDrawRectAlt(x + RW(lbl_804CBD00), y2 - RH(lbl_804CBD00), w - RW(lbl_804CBD00) * 2, RH(lbl_804CBD00), fl, &lbl_804CBD08, 2);
    SPR(0x70);
    spriteQuadDrawRectAlt(x, y + RH(lbl_804CBD00), RW(lbl_804CBD00), h - RH(lbl_804CBD00) * 2, fl, &lbl_804CBD10, 0);
    spriteQuadDrawRectAlt(x2 - RW(lbl_804CBD00), y + RH(lbl_804CBD00), RW(lbl_804CBD00), h - RH(lbl_804CBD00) * 2, fl, &lbl_804CBD10, 1);
    SPR(0x71);
    spriteQuadDrawRectAlt(x + RW(lbl_804CBD00), y + RH(lbl_804CBD00), w - RW(lbl_804CBD00) * 2, h - RH(lbl_804CBD00) * 2, fl, &lbl_804CBD18, 0);
}

void shopInfoPanelFrameDraw(s16 x, s16 y, s16 w, s16 h, u8 a, u16 fl) {
    int y2, x2;
    Color c(0, 0, 0, a);
    SPR(0x81);
    spriteQuadDrawTinted(x, y, RW(lbl_804CBD88), RH(lbl_804CBD88), fl, &lbl_804CBD88, c, 0);
    x2 = x + w;
    spriteQuadDrawTinted(x2 - RW(lbl_804CBD88), y, RW(lbl_804CBD88), RH(lbl_804CBD88), fl, &lbl_804CBD88, c, 1);
    y2 = y + h;
    spriteQuadDrawTinted(x, y2 - RH(lbl_804CBD88), RW(lbl_804CBD88), RH(lbl_804CBD88), fl, &lbl_804CBD88, c, 2);
    spriteQuadDrawTinted(x2 - RW(lbl_804CBD88), y2 - RH(lbl_804CBD88), RW(lbl_804CBD88), RH(lbl_804CBD88), fl, &lbl_804CBD88, c, 3);
    SPR(0x82);
    tintedFrameQuadDrawSheet(x + RW(lbl_804CBD88), y, w - RW(lbl_804CBD88) * 2, RH(lbl_804CBD88), fl, &lbl_804CBD90, c, 0);
    tintedFrameQuadDrawSheet(x + RW(lbl_804CBD88), y2 - RH(lbl_804CBD88), w - RW(lbl_804CBD88) * 2, RH(lbl_804CBD88), fl, &lbl_804CBD90, c, 2);
    SPR(0x83);
    tintedFrameQuadDrawSheet(x, y + RH(lbl_804CBD88), RW(lbl_804CBD88), h - RH(lbl_804CBD88) * 2, fl, &lbl_804CBD98, c, 0);
    tintedFrameQuadDrawSheet(x2 - RW(lbl_804CBD88), y + RH(lbl_804CBD88), RW(lbl_804CBD88), h - RH(lbl_804CBD88) * 2, fl, &lbl_804CBD98, c, 1);
    SPR(0x84);
    tintedFrameQuadDrawSheet(x + RW(lbl_804CBD88), y + RH(lbl_804CBD88), w - RW(lbl_804CBD88) * 2, h - RH(lbl_804CBD88) * 2, fl, &lbl_804CBDA0, c, 0);
}
#pragma use_lmw_stmw off

extern u8 lbl_804CF840[8];
}
static inline void Inner(s16 x, s16 y, s16 w, s16 h, u16 fl) {
    int y2, x2;
    SPR(0x78);
    spriteQuadDrawRect(x, y, RW(lbl_804CBD50), RH(lbl_804CBD50), fl, &lbl_804CBD50, 0);
    x2 = x + w;
    spriteQuadDrawRect(x2 - RW(lbl_804CBD50), y, RW(lbl_804CBD50), RH(lbl_804CBD50), fl, &lbl_804CBD50, 1);
    y2 = y + h;
    spriteQuadDrawRect(x, y2 - RH(lbl_804CBD50), RW(lbl_804CBD50), RH(lbl_804CBD50), fl, &lbl_804CBD50, 2);
    spriteQuadDrawRect(x2 - RW(lbl_804CBD50), y2 - RH(lbl_804CBD50), RW(lbl_804CBD50), RH(lbl_804CBD50), fl, &lbl_804CBD50, 3);
    SPR(0x79);
    spriteQuadDrawRectAlt(x + RW(lbl_804CBD50), y, w - RW(lbl_804CBD50) * 2, RH(lbl_804CBD50), fl, &lbl_804CBD58, 0);
    spriteQuadDrawRectAlt(x + RW(lbl_804CBD50), y2 - RH(lbl_804CBD50), w - RW(lbl_804CBD50) * 2, RH(lbl_804CBD50), fl, &lbl_804CBD58, 2);
    SPR(0x7A);
    spriteQuadDrawRectAlt(x, y + RH(lbl_804CBD50), RW(lbl_804CBD50), h - RH(lbl_804CBD50) * 2, fl, &lbl_804CBD60, 0);
    spriteQuadDrawRectAlt(x2 - RW(lbl_804CBD50), y + RH(lbl_804CBD50), RW(lbl_804CBD50), h - RH(lbl_804CBD50) * 2, fl, &lbl_804CBD60, 1);
    SPR(0x7B);
    spriteQuadDrawRectAlt(x + RW(lbl_804CBD50), y + RH(lbl_804CBD50), w - RW(lbl_804CBD50) * 2, h - RH(lbl_804CBD50) * 2, fl, &lbl_804CBD68, 0);
}
extern "C" {
#define BIGWIN(name) \
void name(s16 x, s16 y, s16 w, s16 h, u16 fl) { \
    int ch = RH(lbl_804CBD78); \
    int cw = RW(lbl_804CBD80); \
    SPR(0x7F); \
    int iw = w - cw * 2; \
    int ix = x + cw; \
    spriteQuadDrawRectAlt(ix, y, iw, RH(lbl_804CBD78), fl, &lbl_804CBD78, 0); \
    spriteQuadDrawRectAlt(ix, y + h - RH(lbl_804CBD78), iw, RH(lbl_804CBD78), fl, &lbl_804CBD78, 2); \
    SPR(0x80); \
    int ih = h - ch * 2; \
    int iy = y + ch; \
    spriteQuadDrawRectAlt(x, iy, RW(lbl_804CBD80), ih, fl, &lbl_804CBD80, 0); \
    spriteQuadDrawRectAlt(x + w - RW(lbl_804CBD80), iy, RW(lbl_804CBD80), ih, fl, &lbl_804CBD80, 1); \
    Alpha(3.0f); \
    Color a(lbl_804CF840[4], lbl_804CF840[5], lbl_804CF840[6], lbl_804CF840[7]); \
    Color b(a); \
    frameQuadDrawStyled(ix, iy, iw, ih, fl, b, 0); \
    Alpha(-3.0f); \
    Alpha(2.9f); \
    Inner(x + 0xC, y + 0xE0, w - 0x18, h - 0xEC, 0x10); \
    Alpha(-2.9f); \
}

#pragma use_lmw_stmw off




void framedPanelDraw(s16 x, s16 y, u16 fl) {
    f32 s; int y2; int x2; void* st;
    st = drawStateMatrixGet(&s);
    Alpha(3.0f);
    SPR(0x72);
    spriteQuadDrawRectAlt(x, y, 0x260, RH(lbl_804CBD20), fl, &lbl_804CBD20, 0);
    spriteQuadDrawRectAlt(x, y + RH(lbl_804CBD20), 0x260, RH(lbl_804CBD20), fl, &lbl_804CBD20, 2);
    Alpha(-0.1f);
    SPR(0x73);
    if (widescreenFlagGet() != 0) {
        spriteQuadDrawRectAlt(x + 0x33, y + 0x33, (s16)(0.7638191f * RW(lbl_804CBD28)), RH(lbl_804CBD28), fl, &lbl_804CBD28, 0);
    } else {
        spriteQuadDrawRect(x + 0x33, y + 0x33, RW(lbl_804CBD28), RH(lbl_804CBD28), fl, &lbl_804CBD28, 0);
    }
    x += 0x69;
    y += 0x24;
    SPR(0x74);
    spriteQuadDrawRect(x, y, RW(lbl_804CBD30), RH(lbl_804CBD30), fl, &lbl_804CBD30, 0);
    x2 = x + 0xB0;
    spriteQuadDrawRect(x2 - RW(lbl_804CBD30), y, RW(lbl_804CBD30), RH(lbl_804CBD30), fl, &lbl_804CBD30, 1);
    y2 = y + 0x3A;
    spriteQuadDrawRect(x, y2 - RH(lbl_804CBD30), RW(lbl_804CBD30), RH(lbl_804CBD30), fl, &lbl_804CBD30, 2);
    spriteQuadDrawRect(x2 - RW(lbl_804CBD30), y2 - RH(lbl_804CBD30), RW(lbl_804CBD30), RH(lbl_804CBD30), fl, &lbl_804CBD30, 3);
    SPR(0x75);
    spriteQuadDrawRectAlt(x + RW(lbl_804CBD30), y, 0xB0 - RW(lbl_804CBD30) * 2, RH(lbl_804CBD38), fl, &lbl_804CBD38, 0);
    spriteQuadDrawRectAlt(x + RW(lbl_804CBD30), y2 - RH(lbl_804CBD38), 0xB0 - RW(lbl_804CBD30) * 2, RH(lbl_804CBD38), fl, &lbl_804CBD38, 2);
    SPR(0x76);
    spriteQuadDrawRectAlt(x, y + RH(lbl_804CBD30), RW(lbl_804CBD40), 0x3A - RH(lbl_804CBD30) * 2, fl, &lbl_804CBD40, 0);
    spriteQuadDrawRectAlt(x2 - RW(lbl_804CBD40), y + RH(lbl_804CBD30), RW(lbl_804CBD40), 0x3A - RH(lbl_804CBD30) * 2, fl, &lbl_804CBD40, 1);
    drawStateMatrixSetDepth(st, s);
}

extern u8 lbl_804CF7FF[8];
typedef unsigned long long u64;
u64 OSGetTime();
u64 fn_8028C418(u64, u64);
u64 fn_8028C634(u64, u64);
#if TARGET_PC   /* float width of the definition: PowerPC registers hold both, host registers do not */
f32 fn_8028C764(u64);
#else
f64 fn_8028C764(u64);
#endif
f64 fn_80295940(f64);
void tplGetCiTextureAndPalette(void*, void*, void*, int, int);
#define ALPHAQ(v) do { gfxStateBegin(); gfxDepthAdd(v); gfxStateEnd(); } while (0)

}
