#include "game/names.h"
#if TARGET_PC
#include "fe10/panel_replay.h"
#endif
#include "game/rF_8017F400/types.h"
#pragma auto_inline off
extern "C" {
struct C4 { u8 r, g, b, a; };
struct TexH { u16 x0, x2; };
#if TARGET_PC
typedef struct LData { FE10_P32(void) arch; u8 p4[0x10]; FE10_P32(void) x14; u8 p18[0x10]; int x28; } LData;
#else
typedef struct LData { void* arch; u8 p4[0x10]; void* x14; u8 p18[0x10]; int x28; } LData;
#endif
extern LData* lbl_804CB9BC;
extern char lbl_8036DCE0[];
extern void tutorialMenuDrawTabs(void);
extern void tutorialMenuArrowDraw(void);
extern void gfxDepthAddInState(f32);
extern void gfxSelectScreenMatrix(void);
extern void* tplGetEntry(void*, int);
extern const u8* textColourGet(int);
#if TARGET_PC
extern FE10_PROTO void tplEntryQuadDraw(void* a, int b, fe10_rgba, int d, u32 fl, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_801BC88C(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12) tplEntryQuadDraw(a0, a1, *(const fe10_rgba*)(a2), a3, a4, a5, a6, a7, a8, a9, a10, a11, a12)  /* FE10_PROTO */
#else
extern void tplEntryQuadDraw(void* a, int b, C4* c, int d, u32 fl, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8);
#endif
extern const char* messageTextResolve(const char*);
extern int textWidthEscaped(const char*, int, f32);
extern void textDrawFormattedSized(f32 a, f32 b, s16 x, s16 y, u8 c, int d, int e, const char* fmt, ...);
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
extern void transformSetTranslateScale(f32, f32, f32, f32);
extern void gfxSetAlphaScale(int);
extern void textDrawWithShadowThunk(const char*, int, int, int);
extern void scrollGaugeDraw(void*);

void tutorialMenuDraw(void) {
    C4 c;
    C4 t;
/*P*/
    u16 h;
    u16 w;
    const char* s;
/*E*/
#if TARGET_PC
    fe10_menu_begin(lbl_804CB9BC, lbl_804CB9BC, FE10_TUTORIAL);
#endif
    gfxStateBegin();
    gfxSetAlphaScale(0xFF);
    transformSetTranslateScale(0.0f, 0.0f, 150.0f, 1.0f);
    gfxStateEnd();
    {
    TexH** q = (TexH**)tplGetEntry(lbl_804CB9BC->arch, 0);
    w = (*q)->x2;
    h = (*q)->x0;
    const u8* cp = textColourGet(1);
    c.r = cp[0]; c.g = cp[1]; c.b = cp[2]; c.a = 0xFF;
    q = (TexH**)tplGetEntry(lbl_804CB9BC->arch, 0);
    {
    f32 x = 0.0f;
    u16 tw = (*q)->x2, th = (*q)->x0;
    *(u32*)&t = *(u32*)&c;
    tplEntryQuadDraw(lbl_804CB9BC->arch, 0, &t, 0x11, 0, x, x, x + w, x + h, x, x, tw, th);
    }
    }
    {
    char* b = lbl_8036DCE0;
    s = messageTextResolve(b + 0x11F);
    gfxDepthAddInState(-1.0f);
    gfxSelectScreenMatrix();
    textDrawFormattedSized(0.8f, 0.0f, 0x1D8 - textWidthEscaped(s, -1, 1.0f) / 2, 0x1E, 0x37, 1, 0, s);
    gfxDepthAddInState(1.0f);
    tutorialMenuDrawTabs();
    tutorialMenuArrowDraw();
    switch (lbl_804CB9BC->x28) {
    case 2: s = messageTextResolve(b + 0x125); break;
    case 1: s = messageTextResolve(b + 0x131); break;
    case 0: s = messageTextResolve(b + 0x13C); break;
    }
    }
    gfxDepthAddInState(-7.0f);
    textDrawWithShadowThunk(s, 0xFF, 0xFF, 0);
    gfxDepthAddInState(7.0f);
    scrollGaugeDraw(lbl_804CB9BC->x14);
    gfxStateBegin();
    gfxSetAlphaScale(0xFF);
    gfxStateEnd();
#if TARGET_PC
    fe10_menu_end();
#endif
}
}
