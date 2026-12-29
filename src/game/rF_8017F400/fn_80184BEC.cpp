#include "game/names.h"
/* panelFrameDraw: framed box with two sprites and a number. */
#include "game/rF_8017F400/types.h"
extern "C" {
typedef struct TexH { u16 x0, x2; } TexH;
extern void* tplGetEntry(void*, int);
extern u8* textColourGet(int);
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
#if TARGET_PC
extern FE10_PROTO void gfxStateLoadTexture(p32arg, int);
#else
extern void gfxStateLoadTexture(int, int);
#endif
extern void transformSetTranslateScale(f32, f32, f32, f32);
extern void gfxSetAlphaScale(int);
extern void gfxSetRgbScale(int);
extern void gfxDepthAddInState(f32);
extern void gfxSelectScreenMatrix(void);
extern void tplEntryQuadDraw(void* a, int b, GXColor c, int d, u32 fl, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8);
extern void gfxDrawBegin(int);
extern void gfxDrawEnd(void);
extern void gfxSetQuadPos(f32, f32);
extern void gfxSetQuadRect(f32, f32, f32, f32);
extern void gfxSetColour(int, int, int, int);
extern void gfxSetColourPacked(GXColor);
extern void drawStateQuadFinish(int);
extern void gfxSetQuadCorner1Y(f32);
extern void gfxAppendText(const char*);
extern int widescreenFlagGet(void);
extern int fn_80290DDC(char*, const char*, ...);
#if TARGET_PC
typedef struct BoxD { u8 pad[0x50]; int x50; u8 pad54[0x60-0x54]; FE10_P32(void) arch; } BoxD;
#else
typedef struct BoxD { u8 pad[0x50]; int x50; u8 pad54[0x60-0x54]; void* arch; } BoxD;
#endif
extern char lbl_8036BC00[];
static inline void Fill(f32 x, f32 y, f32 w, f32 h, int r, int g, int b, int a) {
    gfxDrawBegin(2);
    gfxSetQuadRect(x, y, w, h);
    gfxSetColour(r, g, b, a);
    drawStateQuadFinish(0);
    gfxDrawEnd();
}
static inline void Box(f32 x, f32 y) {
    s16 w = 0x13a, h = 0x42;
    Fill(1.0f + x, 1.0f + y, w - 2, h - 2, 0, 0, 0, 0x80);
    gfxDepthAddInState(-1.0f);
    Fill(x, y, w, 1.0f, 0xff, 0xff, 0xff, 0x40);
    Fill(x, y + h - 1.0f, w, 1.0f, 0xff, 0xff, 0xff, 0x40);
    Fill(x, 1.0f + y, 1.0f, h - 2, 0xff, 0xff, 0xff, 0x40);
    Fill(x + w - 1.0f, 1.0f + y, 1.0f, h - 2, 0xff, 0xff, 0xff, 0x40);
}
static inline GXColor mk(const u8* p, u8 a) { GXColor c; c.r = p[0]; c.g = p[1]; c.b = p[2]; c.a = a; return c; }
static inline void DrawC(void* arch, int tile, GXColor c, f32 x, f32 y, f32 w, f32 h) {
    TexH** t = (TexH**)tplGetEntry(arch, tile);
    f32 tw = (*t)->x2, th = (*t)->x0;
    tplEntryQuadDraw(arch, tile, c, 0x11, 0, x, y, x + w, y + h, 0.0f, 0.0f, tw, th);
}
static inline void Tile(void* arch, int tile, f32 x, f32 y) {
    TexH** t = (TexH**)tplGetEntry(arch, tile);
    f32 w = (*t)->x2;
    f32 h = (*t)->x0;
    DrawC(arch, tile, mk(textColourGet(1), 0xFF), x, y, w, h);
}
void panelFrameDraw(BoxD* p, f32 x, f32 y) {
    char buf[0x10];
    gfxDepthAddInState(-1.0f);
    gfxStateBegin();
    gfxStateLoadTexture(0, 0x12);
    gfxStateEnd();
    Box(x, y);
    Tile(p->arch, 2, 18.0f + x, 14.0f + y);
    Tile(p->arch, 3, 276.0f + x, 16.0f + y);
    fn_80290DDC(buf, lbl_8036BC00, p->x50);
    gfxSelectScreenMatrix();
    gfxDrawBegin(5);
    if (widescreenFlagGet() == 0) gfxSetQuadPos(150.0f + x, 14.0f + y);
    else gfxSetQuadPos(172.0f + x, 14.0f + y);
    gfxSetColour(0xd2, 0xb4, 0x6c, 0xff);
    gfxSetQuadCorner1Y(1.5f);
    gfxAppendText(buf);
    gfxDepthAddInState(2.0f);
}
}
