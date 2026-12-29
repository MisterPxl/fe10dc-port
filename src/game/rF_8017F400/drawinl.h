#include "game/names.h"
/* Shared declarations and inlines for the 0x801BD420..0x801C5874 draw functions.
   gfxDepthAddInState, gfxSelectScreenMatrix, tplEntryDrawScaledPulse and tplEntryDrawRectPulse were auto-inlined by the original
   compiler in later functions of their file, so they appear here as static inlines. */
#ifndef RF_DRAWINL_H
#define RF_DRAWINL_H
#include "game/rF_8017F400/types.h"
extern "C" {
typedef struct GXColor2 { u8 r,g,b,a; } GXColor2;
typedef struct TexH { u16 x0, x2; } TexH;
extern void* lbl_804CB588;
extern char lbl_8036E118[];
extern void* tplGetEntry(void*, int);
extern u8* textColourGet(int);
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
extern void gfxDepthAdd(f32);
#if TARGET_PC
extern FE10_PROTO void gfxStateLoadTexture(p32arg, int);
#else
extern void gfxStateLoadTexture(int, int);
#endif
extern void gfxSetAlphaScale(int);
extern void transformSetTranslateScale(f32, f32, f32, f32);
extern void tplEntryQuadDraw(void* a, int b, GXColor2 c, int d, u32 fl, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8);
extern int widescreenFlagGet(void);
extern void textDrawFormattedSized(f32 a, f32 b, s16 x, s16 y, u8 c, int d, int e, const char* fmt, ...);
extern int textWidthEscaped(const char*, int, f32);
extern int fn_80291188(const char*, const char*);
extern char* strcpy(char*, const char*);
extern const char* messageTextResolve(const char*);
extern int fn_80290DDC(char*, const char*, ...);
extern char* fn_80291110(char*, const char*);
extern void gfxDrawBegin(int);
extern void gfxDrawEnd(void);
extern void gfxSetQuadPos(f32, f32);
extern void gfxSetQuadCorner0(f32, f32, f32, f32);
extern void gfxSetQuadCorner1(f32, f32, f32, f32);
extern void gfxSetColourPacked(GXColor2);
extern void drawStateQuadFinish(int);
extern void gfxSetAlpha(int);
extern void gfxSetQuadCorner1Y(f32);
extern void gfxTextSetOffsetXColour(int, void*, f32);
extern void gfxAppendText(const char*);

static inline void SetScale(f32 v) { gfxStateBegin(); gfxDepthAdd(v); gfxStateEnd(); }
static inline void FontReset(void) { gfxStateBegin(); gfxStateLoadTexture(0, 0x13); gfxStateEnd(); }
static inline GXColor2 mk(const u8* p, u8 a) { GXColor2 c; c.r = p[0]; c.g = p[1]; c.b = p[2]; c.a = a; return c; }
static inline void DrawC(void* arch, int tile, GXColor2 c, u32 fl, f32 x, f32 y, f32 w, f32 h) {
    TexH** t = (TexH**)tplGetEntry(arch, tile);
    f32 tw = (*t)->x2, th = (*t)->x0;
    tplEntryQuadDraw(arch, tile, c, 0x11, fl, x, y, x + w, y + h, 0.0f, 0.0f, tw, th);
}
/* tplEntryDrawRectPulse, inlined (c first, then the by-value temp) */
static inline void Sprite(int col, u8 alpha, int tile, u32 fl, f32 x, f32 y, f32 w, f32 h) {
    DrawC(lbl_804CB588, tile, mk(textColourGet(col), alpha), fl, x, y, w, h);
}
/* Same code; the stack temp comes before c. Inline depth sets the stack order. */
static inline void Sprite2(int col, u8 alpha, int tile, u32 fl, f32 x, f32 y, f32 w, f32 h) {
    u8* p = textColourGet(col);
    GXColor2 c;
    void* arch;
    TexH** t;
    c.r = p[0]; c.g = p[1]; c.b = p[2]; c.a = alpha;
    arch = lbl_804CB588;
    t = (TexH**)tplGetEntry(arch, tile);
    {
    f32 tw = (*t)->x2, th = (*t)->x0;
    tplEntryQuadDraw(arch, tile, c, 0x11, fl, x, y, x + w, y + h, 0.0f, 0.0f, tw, th);
    }
}
static inline void Sprite4(int col, u8 alpha, int tile, u32 fl, f32 x, f32 y, f32 w, f32 h) { Sprite2(col, alpha, tile, fl, x, y, w, h); }
static inline void Sprite3(int col, u8 alpha, int tile, u32 fl, f32 x, f32 y, f32 w, f32 h) { Sprite4(col, alpha, tile, fl, x, y, w, h); }
/* tplEntryDrawScaledPulse, inlined */
static inline void Tile(int col, u8 alpha, int tile, u32 fl, f32 x, f32 y, f32 sc) {
    TexH** t = (TexH**)tplGetEntry(lbl_804CB588, tile);
    f32 w = (*t)->x2;
    f32 h = (*t)->x0;
    Sprite(col, alpha, tile, fl, x, y, w * sc, h * sc);
}
/* Other forms of the same code: the nesting only changes the stack slot order. */
static inline void Tile1(int col, u8 alpha, int tile, u32 fl, f32 x, f32 y, f32 sc) {
    TexH** t = (TexH**)tplGetEntry(lbl_804CB588, tile);
    f32 w = (*t)->x2;
    f32 h = (*t)->x0;
    DrawC(lbl_804CB588, tile, mk(textColourGet(col), alpha), fl, x, y, w * sc, h * sc);
}
static inline void TileF(int col, u8 alpha, int tile, u32 fl, f32 x, f32 y, f32 sc) {
    TexH** t = (TexH**)tplGetEntry(lbl_804CB588, tile);
    f32 w = (*t)->x2;
    f32 h = (*t)->x0;
    Sprite2(col, alpha, tile, fl, x, y, w * sc, h * sc);
}
static inline void TileG(int col, u8 alpha, int tile, u32 fl, f32 x, f32 y, f32 sc) {
    TexH** t = (TexH**)tplGetEntry(lbl_804CB588, tile);
    f32 w = (*t)->x2;
    f32 h = (*t)->x0;
    Sprite3(col, alpha, tile, fl, x, y, w * sc, h * sc);
}
static inline void SpriteE(int col, u8 alpha, int tile, u32 fl, f32 x, f32 y, f32 w, f32 h) {
    GXColor2 c = mk(textColourGet(col), alpha);
    DrawC(lbl_804CB588, tile, c, fl, x, y, w, h);
}
static inline void SpriteM(int col, u8 alpha, int tile, u32 fl, f32 x, f32 y, f32 w, f32 h) {
    GXColor2 c = mk(textColourGet(col), alpha);
    void* arch = lbl_804CB588;
    TexH** t = (TexH**)tplGetEntry(arch, tile);
    f32 tw = (*t)->x2, th = (*t)->x0;
    tplEntryQuadDraw(arch, tile, c, 0x11, fl, x, y, x + w, y + h, 0.0f, 0.0f, tw, th);
}
static inline void DrawP(void* arch, int tile, GXColor2 c, u32 fl, f32 x, f32 y, f32 w, f32 h) {
    TexH** t;
    t = (TexH**)tplGetEntry(arch, tile);
    {
    f32 tw = (*t)->x2, th = (*t)->x0;
    tplEntryQuadDraw(arch, tile, c, 0x11, fl, x, y, x + w, y + h, 0.0f, 0.0f, tw, th);
    }
}
static inline void SpriteN(int col, u8 alpha, int tile, u32 fl, f32 x, f32 y, f32 w, f32 h) {
    u8* p = textColourGet(col);
    GXColor2 c;
    c.r = p[0]; c.g = p[1]; c.b = p[2]; c.a = alpha;
    DrawP(lbl_804CB588, tile, c, fl, x, y, w, h);
}
static inline void SpriteO(int col, u8 alpha, int tile, u32 fl, f32 x, f32 y, f32 w, f32 h) {
    u8* p = textColourGet(col);
    GXColor2 c;
    c.r = p[0]; c.g = p[1]; c.b = p[2]; c.a = alpha;
    {
    void* arch = lbl_804CB588;
    DrawC(arch, tile, c, fl, x, y, w, h);
    }
}
static inline void SpriteP(int col, u8 alpha, int tile, u32 fl, f32 x, f32 y, f32 w, f32 h) {
    DrawP(lbl_804CB588, tile, mk(textColourGet(col), alpha), fl, x, y, w, h);
}
static inline void TileE(int col, u8 alpha, int tile, u32 fl, f32 x, f32 y, f32 sc) {
    TexH** t = (TexH**)tplGetEntry(lbl_804CB588, tile);
    f32 w = (*t)->x2;
    f32 h = (*t)->x0;
    SpriteE(col, alpha, tile, fl, x, y, w * sc, h * sc);
}
#define WRAPT(N, B) static inline void N(int col, u8 alpha, int tile, u32 fl, f32 x, f32 y, f32 sc) { B(col, alpha, tile, fl, x, y, sc); }
#define WRAPS(N, B) static inline void N(int col, u8 alpha, int tile, u32 fl, f32 x, f32 y, f32 w, f32 h) { B(col, alpha, tile, fl, x, y, w, h); }
WRAPT(TileW, Tile) WRAPT(Tile1W, Tile1) WRAPT(TileFW, TileF) WRAPT(TileGW, TileG) WRAPT(TileEW, TileE)
WRAPS(SpriteMW, SpriteM) WRAPS(SpriteNW, SpriteN) WRAPS(SpriteOW, SpriteO) WRAPS(SpritePW, SpriteP) WRAPS(SpriteW, Sprite) WRAPS(Sprite2W, Sprite2) WRAPS(Sprite3W, Sprite3) WRAPS(SpriteEW, SpriteE)
static inline void Hdr(int tile, f32 x, f32 y) {
    f32 w, h;
    TexH** t = (TexH**)tplGetEntry(lbl_804CB588, tile);
    u16 a, b; a = (*t)->x2; b = (*t)->x0;
    if (widescreenFlagGet()) w = 0.764f * a; else w = a;
    h = b;
    DrawC(lbl_804CB588, tile, mk(textColourGet(1), 0xFF), 0, x - 0.5f * w, y, w, h);
}
static inline void Bar(u8 a, f32 x, f32 y, f32 w, int tile) {
    TileG(1, a, tile, 0, x, y, 1.0f);
    SpriteW(1, a, tile + 1, 0, 3.0f + x, y, w, 8.0f);
    TileF(1, a, tile + 2, 0, 3.0f + x + w, y, 1.0f);
}
/* outlined text run */
static inline void TextCol(const char* s, f32 x, f32 y, int col) {
    gfxDrawBegin(5);
    gfxSetQuadPos(x, y);
    gfxSetColourPacked(*(GXColor2*)textColourGet(col));
    gfxTextSetOffsetXColour(1, textColourGet(0x2A), 1.0f);
    gfxAppendText(s);
    gfxDrawEnd();
}
}
#endif
