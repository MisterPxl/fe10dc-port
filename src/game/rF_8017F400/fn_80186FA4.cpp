#include "game/names.h"
#if TARGET_PC
#include "fe10/panel_replay.h"
#endif
/* Config menu line draw and frame draw. StringPool is scaffolding: it sets the pool offsets and is not game code. */
#include "game/rF_8017F400/types.h"
#pragma auto_inline off
#pragma pool_strings on
extern "C" {
/* (not force_active, and a name of its own: MWLD strips it, and the global name does not clash with the
   other files' StringPool scaffolding in the link) */
#pragma push
#pragma force_active off
void StringPool_80186FA4(const char** p) {
    p[0] = "%s %s %s";
    p[1] = "MCFG_SELE_ITEMS";
    p[2] = "MCFG_SELE_CONTENTS";
    p[3] = "MCFG_RETURN";
}
#pragma pop
typedef struct GXColor2 { u8 r,g,b,a; } GXColor2;
typedef struct TexH { u16 x0, x2; } TexH;
#if TARGET_PC
typedef struct Cfg { u8 pad[0x30]; FE10_P32(void) arch; u8 x34; u8 pad35[7]; f32 x3c; u8 pad40[8]; u8 x48; u8 pad49[0x58-0x49]; int x58; int x5C; FE10_P32(void) x60; u8 pad64[0x7D-0x64]; u8 x7D[1]; } Cfg;
#else
typedef struct Cfg { u8 pad[0x30]; void* arch; u8 x34; u8 pad35[7]; f32 x3c; u8 pad40[8]; u8 x48; u8 pad49[0x58-0x49]; int x58; int x5C; void* x60; u8 pad64[0x7D-0x64]; u8 x7D[1]; } Cfg;
#endif
extern u8 lbl_803881E8[];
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
extern void gfxSetAlphaScale(int);
extern void transformSetTranslateScale(f32, f32, f32, f32);
extern void* tplGetEntry(void*, int);
extern u8* textColourGet(int);
#if TARGET_PC
extern FE10_PROTO void tplEntryQuadDraw(void* a, int b, fe10_rgba, int d, u32 fl, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_801BC88C(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12) tplEntryQuadDraw(a0, a1, *(const fe10_rgba*)(a2), a3, a4, a5, a6, a7, a8, a9, a10, a11, a12)  /* FE10_PROTO */
#else
extern void tplEntryQuadDraw(void* a, int b, GXColor2* c, int d, u32 fl, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8);
#endif
extern void gfxDepthAddInState(f32);
extern void gfxSelectScreenMatrix(void);
extern const char* messageTextResolve(const char*);
extern int textWidthEscaped(const char*, int, f32);
extern void textDrawFormattedSized(f32 a, f32 b, s16 x, s16 y, u8 c, int d, int e, const char* fmt, ...);
extern void optionMenuRowsDraw(Cfg*);
extern void cursorFrameSlideDraw(Cfg*);
extern int fn_80290DDC(char*, const char*, ...);
extern void textDrawWithShadowThunk(char*, int, int, int);
extern void scrollbarSetScrollRow(void*, int);
extern void scrollGaugeDraw(void*);

void optionMenuFrameQuadDraw(f32 x0, f32 y0, f32 x1, f32 y1, const GXColor2* c) {
    gfxStateBegin();
    gfxStateLoadTexture(0, 0x12);
    gfxStateEnd();
    if (x0 > x1) {
        f32 ty, tx; tx = x0; ty = y0;
        x0 = x1; y0 = y1; x1 = tx; y1 = ty;
    }
    gfxDrawBegin(4);
    gfxSetQuadRect(x0, y0, x1 - x0, y1 - y0);
    gfxSetColour(c->r, c->g, c->b, c->a);
    drawStateQuadFinish(0);
    gfxDrawEnd();
}
static inline void Dr2(void* arch, int tile, GXColor2* c, GXColor2* t, f32 x1, f32 y1, f32 x2, f32 y2, u16 th, u16 tw) {
    *(u32*)t = *(u32*)c;
    tplEntryQuadDraw(arch, tile, t, 0x11, 0, x1, y1, x2, y2, 0.0f, 0.0f, tw, th);
}
static inline u8* EntAt(int k) { u8* p; if (k < 0) return 0; p = lbl_803881E8 + (k << 4); if (k >= 0x1D) p = 0; return p; }
void optionMenuHeaderDraw(Cfg* c) {
    GXColor2 kt;
    GXColor2 k;
    if (c->x34 & 1) return;
    c->x58 = -1;
    c->x5C = -1;
#if TARGET_PC
    fe10_menu_begin(c, c, FE10_OPTIONS);
#endif
    gfxStateBegin();
    gfxSetAlphaScale(0xff);
    transformSetTranslateScale(0.0f, 0.0f, 140.0f, 1.0f);
    gfxStateEnd();
    {
    u16 w;
    u16 h;
    void* arch = c->arch;
    TexH** t = (TexH**)tplGetEntry(arch, 0);
    w = (*t)->x2; h = (*t)->x0;
    u8* pp = textColourGet(1);
    k.r = pp[0]; k.g = pp[1]; k.b = pp[2]; k.a = 0xFF;
    TexH** t2 = (TexH**)tplGetEntry(arch, 0);
    {f32 x=0.0f; f32 y=0.0f; Dr2(arch, 0, &k, &kt, x, y, x + (f32)w, y + (f32)h, (*t2)->x0, (*t2)->x2);}
    }
    gfxDepthAddInState(-1.0f);
    {
#if TARGET_PC
    const char* s = messageTextResolve(((const char*)fe10_p32(*(u32*)(EntAt(c->x7D[c->x48]) + 0xc))));
#else
    const char* s = messageTextResolve(*(const char**)(EntAt(c->x7D[c->x48]) + 0xc));
#endif
    int w;
    gfxSelectScreenMatrix();
    w = textWidthEscaped(s, -1, 0.9f) / 2;
    textDrawFormattedSized(0.9f, 0.0f, 0x130 - w, 0x42, 1, 0, 0, s);
    }
    gfxDepthAddInState(1.0f);
    optionMenuRowsDraw(c);
    gfxDepthAddInState(-5.0f);
    {
    char b[0x80];
    fn_80290DDC(b, "%s %s %s", messageTextResolve("MCFG_SELE_ITEMS"), messageTextResolve("MCFG_SELE_CONTENTS"), messageTextResolve("MCFG_RETURN"));
    textDrawWithShadowThunk(b, 0xff, 0xff, 0);
    }
    gfxDepthAddInState(5.0f);
    cursorFrameSlideDraw(c);
    {f32 a=c->x3c; scrollbarSetScrollRow(c->x60, (int)(32.0f * a));}
    scrollGaugeDraw(c->x60);
    gfxStateBegin();
    gfxSetAlphaScale(0xff);
    gfxStateEnd();
#if TARGET_PC
    fe10_menu_end();
#endif
}
}
