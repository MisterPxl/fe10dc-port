#include "game/names.h"
/* shopCostPanelDrawContent: draw of the two-line price / funds box (label, amount or dashes, unit). */
#include "game/rI_801DD7D4/types.h"
#pragma auto_inline off
extern "C" {
struct C4 { u8 r, g, b, a; };
void gfxStateBegin(void);
void gfxStateEnd(void);
#if TARGET_PC
FE10_PROTO void gfxStateLoadTexture(p32arg, u32);
#else
void gfxStateLoadTexture(int, u32);
#endif
void gfxDepthAdd(f32);
int textLineHeightScaled(f32, int);
const char* messageTextResolve(const char*);
int textWidthEscaped(f32, const char*, int);
void textDrawFormattedSimple(int, int, int, const char*, ...);
void uiTextDrawColour(int, int, int, const char*, ...);
void gfxDrawBegin(int);
void gfxDrawEnd(void);
#if TARGET_PC
FE10_PROTO void gfxSetColourPacked(fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80080508(a0) gfxSetColourPacked(*(const fe10_rgba*)(a0))  /* FE10_PROTO */
#else
void gfxSetColourPacked(C4*);
#endif
void gfxTextSetOffsetXColour(int, void*, f32);
C4* textColourGet(int);
void textDrawNumberAligned(int, int, int, int, int);
int gameDataMoneyGet(void*);
extern char lbl_8036F328[];
extern char lbl_803CAB38[];
}
#if TARGET_PC
class MV { public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18, a0); }
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2];
    f32 sx, sy, sz; u32 flags; FE10_P32(void) parent; int a40; int a44;
};
#else
class MV { public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(void*);
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2];
    f32 sx, sy, sz; u32 flags; void* parent; int a40; int a44;
};
#endif
static inline void numStyle() {
    gfxDrawBegin(5);
    {
        C4 k;
        C4* p = textColourGet(0x1f);
        k.r = p->r; k.g = p->g; k.b = p->b; k.a = p->a;
        gfxSetColourPacked(&k);
    }
    gfxTextSetOffsetXColour(1, textColourGet(0x2a), 1.0f);
}
static inline int adv(int y) { int r = y + 0x1c; return r; }
extern "C" void shopCostPanelDrawContent(MV* o, void* c) {
    int x, y;
    int xr;
    const char* unit;
    s16 uw;
    o->v18(c);
    {
        int t = 0x1c - textLineHeightScaled(1.0f, -1);
        y = ((t + 0xc) >> 1) + o->ty;
    }
    x = o->tx + 0x16;
    gfxStateBegin();
    gfxDepthAdd(-1.0f);
    gfxStateLoadTexture(0, (u16)(o->flags | 3));
    gfxStateEnd();
    unit = messageTextResolve(lbl_8036F328 + 0x2c);
    uw = textWidthEscaped(1.0f, unit, -1);
    textDrawFormattedSimple((s16)x, (s16)y, 0x1e, messageTextResolve(lbl_8036F328 + 0x53));
    textDrawFormattedSimple((s16)((s16)x + 0xb8 - uw), (s16)y, 0x1e, unit);
    if (o->a44 >= 0) {
        numStyle();
        xr = (s16)x + 0xb0;
        textDrawNumberAligned(xr - uw, (s16)y, 0, 0, o->a44);
        gfxDrawEnd();
    } else {
        const char* s = lbl_8036F328 + 0x25;
        s16 w = textWidthEscaped(1.0f, s, -1);
        xr = (s16)x + 0xb0;
        uiTextDrawColour((s16)(xr - uw - w), (s16)y, 0x1f, s);
    }
    y = adv(y);
    unit = messageTextResolve(lbl_8036F328 + 0x2c);
    uw = textWidthEscaped(1.0f, unit, -1);
    textDrawFormattedSimple((s16)x, (s16)y, 0x1e, messageTextResolve(lbl_8036F328 + 0x3f));
    textDrawFormattedSimple((s16)((s16)x + 0xb8 - uw), (s16)y, 0x1e, unit);
    numStyle();
    textDrawNumberAligned(xr - uw, (s16)y, 0, 0, gameDataMoneyGet(lbl_803CAB38));
    gfxDrawEnd();
}
