#include "game/names.h"
#include "game/rB_8002E1C4/helpwin.h"
extern void* lbl_804CB58C;
typedef struct TexObj { u8 data[0x20]; } TexObj;
typedef struct Tex { TexObj tex; u16 w; u16 h; } Tex;
#if TARGET_PC
struct WPers { u8 pad[0x18]; FE10_P32(WPers) x18; u8 pad1c[0xee - 0x1c]; u16 xee; u8 padf0[0x10b - 0xf0]; s8 x10b; };
#else
struct WPers { u8 pad[0x18]; WPers* x18; u8 pad1c[0xee - 0x1c]; u16 xee; u8 padf0[0x10b - 0xf0]; s8 x10b; };
#endif
extern "C" {
void tplGetTextureObject(void* arc, TexObj* tex, int id);
u16 fn_80305DF8(TexObj* tex);
u16 fn_80305E0C(TexObj* tex);
void gfxDrawBegin(int a);
void gfxSetQuadRect(f32 x, f32 y, f32 w, f32 h);
void gfxDrawEnd(void);
s8 unitGetTransformGauge(BUnit* p);
int textLineHeightScaled(f32 a, int b);

void unitInfoCardTransformGaugeDraw(BUnit* p, int x, int y, int v) {
    int id = v >= 0;
    Tex t;
    if (v < 0) v = unitGetTransformGauge(p);
    if (id) unitInfoCardBackdropDraw(x + 0x16, y - 4, 0xde, 0x20);
    gfxDepthAddScoped((-1.0f));
    infoCardFrameDraw(x + 0x1e, y + 0x12, 0xcc, 0xa0);
    gfxDepthAddScoped((-1.0f));
    {
#if TARGET_PC
    u16 f = (skillTableHasName(p->x12c, lbl_804CA4EC) ? (WPers*)p->xf0 : (WPers*)((WPers*)p->xf0)->x18)->xee;
#else
    u16 f = (skillTableHasName(p->x12c, lbl_804CA4EC) ? (WPers*)p->xf0 : ((WPers*)p->xf0)->x18)->xee;
#endif
    if (f & 0x40) id = 0x34;
    else if (f & 0x100) id = 0x35;
    else if (f & 0x80) id = 0x36;
    }
    tplGetTextureObject(lbl_804CB58C, &t.tex, id);
    t.w = fn_80305DF8(&t.tex);
    t.h = fn_80305E0C(&t.tex);
    gfxStateBegin();
    gfxStateLoadTexture(&t.tex, 0x10);
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetQuadRect(x + 0x30, y + ((0x1c - t.h) >> 1), t.w, t.h);
    gfxDrawEnd();
    gfxStateClearTextureScoped();
    textDrawFormattedSized((1.0f), (0.0f), x + 0x58, y + ((0x1c - textLineHeightScaled((1.0f), -1)) >> 1), 1, 1, 0, lbl_80361390 + 0x184, v);
    { int r = skillTableHasName(p->x12c, lbl_804CA4EC); int k = 0x38; if (r == 0) k = 0x37; tplGetTextureObject(lbl_804CB58C, &t.tex, k); }
    t.w = fn_80305DF8(&t.tex);
    t.h = fn_80305E0C(&t.tex);
    gfxStateBegin();
    gfxStateLoadTexture(&t.tex, 0x10);
    gfxStateEnd();
    {
    int w = (106.0f) * (f32)v / (30.0f);
    int h = 8;
    gfxDrawBegin(1);
    gfxSetQuadRect(x + 0x7c, y + 0xc, w, h);
    }
    gfxDrawEnd();
    gfxDepthAddScoped((2.0f));
}

static inline void head(BUnit* p, int h) {
    int i;
    WIN_FRAME(p, h)
    WIN_HP(p, 0, 0x34)
    WIN_ITEMS(p, 0x34)
}
static inline void stat(BUnit* p, int x, int y, int d) {
    int l = ((WPers*)p->xf0)->x10b;
    unitInfoStatBarDrawThunk(x, y, lbl_80361390 + 0x188, unitBaseResistance(p), unitLaguzResistance(p), (s8)(unitEffectiveResistance(p) + d), l, skillTableHasName(p->x12c, lbl_804CA4EC));
}
#define STAT(p, x, y, d) { int xx = x; int yy = y; stat(p, xx, yy, d); }
void unitInfoCardResistancePanelDraw(BUnit* p, int unused, int v) {
    head(p, 0x8c);
    gfxStateClearTextureScoped();
    gfxStateClearTextureScoped();
    STAT(p, 0x1e, 0x50, 0);
    unitInfoCardBackdropDraw(0x16, 0x84, 0xde, 0x20);
    gfxStateClearTextureScoped();
    STAT(p, 0x1e, 0x88, v);
}

void unitInfoCardResistanceHitPanelDraw(BUnit* p, int v) {
    head(p, 0x72);
    gfxStateClearTextureScoped();
    gfxStateClearTextureScoped();
    STAT(p, 0x1e, 0x50, 0);
    infoCardFrameDraw(0x1e, 0x7e, 0xcc, 0xa0);
    gfxDepthAddScoped((-1.0f));
    gfxStateClearTextureScoped();
    textDrawFormattedSized((1.0f), (0.0f), 0x26, 0x6c, 9, 1, 0, messageTextResolve(lbl_80361390 + 0x1b0));
    textDrawFormattedSized((1.0f), (0.0f), 0xa5, 0x6c, 1, 1, 0, lbl_80361390 + 0x1b7, v);
    gfxDepthAddScoped((1.0f));
}
}
