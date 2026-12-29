#include "game/names.h"
/* unitListTextDrawShaded: draw a text line with a scissor mode (0 none, 1..3 the unitListSetScissorRightPane family) and a palette colour. */
#include "game/rF_8017F400/types.h"
extern "C" {
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
extern void transformSetTranslateScale(f32, f32, f32, f32);
#if TARGET_PC
extern FE10_PROTO void gfxStateLoadTexture(p32arg, int);
#else
extern void gfxStateLoadTexture(int, int);
#endif
extern void gfxSetAlphaScale(int);
extern void gfxClearStateCallback(void);
#if TARGET_PC
extern FE10_PROTO void gfxSetStateCallback(ptr32<const void>, ptr32<const void>);
#else
extern void gfxSetStateCallback(void*, void*);
#endif
extern void gfxDrawBegin(int);
extern void gfxSetQuadPos(f32, f32);
extern u8* textColourGet(int);
extern void gfxSetColourPacked(GXColor);
#if TARGET_PC
extern FE10_PROTO void gfxTextSetOffsetXColour(int, const void*, f32);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80080B00(a0, a1, a2) gfxTextSetOffsetXColour(a0, FE10_ADDR(a1), a2)  /* FE10_PROTO */
#else
extern void gfxTextSetOffsetXColour(int, GXColor, f32);
#endif
extern void gfxAppendText(const char*);
extern void gfxDrawEnd(void);
extern void unitListSetScissorRightPane(void);
extern void unitListSetScissorBand(void);
extern void unitListSetScissorRightFull(void);
extern GXColor lbl_804CF2C0;
static inline void SetCol(u8* p) { gfxSetColourPacked(*(GXColor*)p); }
void unitListTextDrawShaded(int mode, int col, const char* s, f32 x, f32 y) {
    if (s == 0) return;
    gfxStateBegin();
    transformSetTranslateScale(x, y, 300.0f, 1.0f);
    gfxStateLoadTexture(0, 0x13);
    gfxSetAlphaScale(0xFF);
    switch (mode) {
    case 1: gfxSetStateCallback((void*)unitListSetScissorBand, 0); break;
    case 2: gfxSetStateCallback((void*)unitListSetScissorRightPane, 0); break;
    case 3: gfxSetStateCallback((void*)unitListSetScissorRightFull, 0); break;
    case 0: gfxClearStateCallback(); break;
    }
    gfxStateEnd();
    gfxDrawBegin(5);
    gfxSetQuadPos(0.0f, 0.0f);
    SetCol(textColourGet((u8)col));
    gfxTextSetOffsetXColour(1, lbl_804CF2C0, 1.0f);
    gfxAppendText(s);
    gfxDrawEnd();
}
}
