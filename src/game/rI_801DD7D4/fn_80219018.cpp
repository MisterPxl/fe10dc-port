#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/rlist.h"
#pragma auto_inline off
#pragma pool_strings on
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
void gfxSetRgbScale(int);
void gfxSetAlphaScale(int);
int textLineHeightScaled(f32, int);
const char* messageTextResolve(const char*);
int textWidthEscaped(f32, const char*, int);
void gfxDrawBegin(int);
void gfxDrawEnd(void);
void gfxSetQuadPos(f32, f32);
void gfxSetColourPacked(C4);
#if TARGET_PC
void drawStateCallbackSet(const void*, const void*);   /* host definition takes pointers (rJ fn_8007DEE4.cpp) */
#else
void drawStateCallbackSet(void*, void*);
#endif
void gfxTextSetOffsetX(int, f32);
void gfxAppendText(const char*);
C4* textColourGet(int);
void textDrawAligned(int, int, int, const char*);
void fn_8031292C(void*, f32, f32, f32);
void fn_803128E0(void*, void*, f32, f32, f32);
void gActorSetRgb(void*, int, int, int);
void gActorSetAlpha(void*, u8);
void gActorPoseUpdate(void*);
f32 uiWindowChainAlpha(void*);
f32 uiWindowChainBrightness(void*);
void shopPreviewModelDraw(void* p);
int itemForgeMightCost(void*, int);
int itemForgeHitCost(void*, int);
int itemForgeCritCost(void*, int);
int itemForgeWeightCost(void*, int);
void forgeOptionWindowCoinRowDraw(s16, s16, s16, int);
void forgeCaptionRuleDraw(int, int, int);
void forgeCaptionRuleAltDraw(int, int, int);
void shopInfoPanelFrameDraw(s16, s16, s16, s16, u8, int);
extern f32 lbl_804CBF00;
typedef void (RObj::*MF)(void*);
#if TARGET_PC
struct FnT { MF f; FE10_P32(void) arg; };
#else
struct FnT { MF f; void* arg; };
#endif
extern MF lbl_8038F7A4;
#if TARGET_PC
struct Sci { s16 x, y, w, h; FE10_P32(void) a8; };
#else
struct Sci { s16 x, y, w, h; void* a8; };
#endif
#if TARGET_PC
struct N3 { u8 p[0x30]; f32 sy, sz; u8 p38[4]; FE10_P32(N3) parent; };
#else
struct N3 { u8 p[0x30]; f32 sy, sz; u8 p38[4]; N3* parent; };
#endif
struct Sb { u8 p[0x1c]; u8 a1c, a1d, a1e, a1f; };
#if TARGET_PC
struct It { FE10_P32(Sb) s; u8 p4; u8 b3 : 5; u8 fl : 1; u8 b0 : 2; u8 p6[0x18]; s8 a1e, a1f, a20, a21; };  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
struct It { Sb* s; u8 p4; u8 b0 : 2; u8 fl : 1; u8 b3 : 5; u8 p6[0x18]; s8 a1e, a1f, a20, a21; };
#endif
#if TARGET_PC
class EV { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C(u32 a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C, a0); } FE10_P32(void) a4; u8 p8[0x20]; };
#else
class EV { public: virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(u32); void* a4; u8 p8[0x20]; };
#endif
#if TARGET_PC
class MV { public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18, a0); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } int v38() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); } int v3C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); }
    int v40() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x40); } int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); } int v48() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x48); } int v4C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x4C); } int v50() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x50); } int v54() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x54); } int v58() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x58); } int v5C(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x5C, a0); } int v60() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x60); } int v64() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x64); } void v68(int a0, int a1, int a2, const char* a3, int a4, int a5, int a6) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x68, a0, a1, a2, a3, a4, a5, a6); }
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2]; f32 sx, sy, sz; u32 flags; FE10_P32(N3) parent; int a40; LNode a44; u8 p50[4]; s16 a54; u8 p56[0xa]; FE10_P32(Sci) a60; FE10_P32(u8) a64; u8 p68[8]; FE10_P32(It) a70; u8 p74[4]; EV e[4];
};
#else
class MV { public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(void*); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(); virtual int v38(); virtual int v3C();
    virtual int v40(); virtual int v44(); virtual int v48(); virtual int v4C(); virtual int v50(); virtual int v54(); virtual int v58(); virtual int v5C(void*); virtual int v60(); virtual int v64(); virtual void v68(int, int, int, const char*, int, int, int);
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2]; f32 sx, sy, sz; u32 flags; N3* parent; int a40; LNode a44; u8 p50[4]; s16 a54; u8 p56[0xa]; Sci* a60; u8* a64; u8 p68[8]; It* a70; u8 p74[4]; EV e[4];
};
#endif
static inline FnT forEach(LNode*& n, LNode* e, FnT f) {
    while (n != e) {
        (n->val->*f.f)(f.arg);
        n = n->next;
    }
    return f;
}
#define CHAIN(o, fld, fn, v0, v1, v2, v3) { \
    N3* p; N3* q; N3* r; N3* t; \
    v0 = (o)->fld; p = (o)->parent; \
    if (p) { v1 = p->fld; q = p->parent; if (q) { v2 = q->fld; r = q->parent; if (r) { v3 = r->fld; t = r->parent; if (t) { v3 *= fn(t); } v2 *= v3; } v1 *= v2; } v0 *= v1; } \
}
#define GET(p, f) ((p)->fl ? (p)->f : 0)
#define SCALE(k) gfxStateBegin(); gfxDepthAdd(k); gfxStateEnd();
#define FLAGS(o, m) gfxStateBegin(); gfxStateLoadTexture(0, (u16)(o->flags | m)); gfxStateEnd();
static const C4 kCol = {0x60, 0x64, 0x6b, 0xff};
void dummy1(const char** p) {
    *p = "FSHOP_ITEMS_%s";
    *p = "xwp/";
    *p = "forge/";
    *p = "_b.cmp";
    *p = "_b.g";
    *p = "_b.gs";
    *p = "_b.tpl";
    *p = "SFX_SYS_CURSOR_WINDOW_MOVE1";
    *p = "MESS_FORGE_KIND";
    *p = "MESS_FORGE_POINT";
    *p = "MESS_FORGE_ABLE";
    *p = "MESS_SHOPINFO_NUM";
    *p = "#E%s";
    *p = "MESS_FORGE_INITIAL_PARAM";
    *p = "MP_POW";
    *p = "MP_HIT";
    *p = "MP_CRIT";
    *p = "MP_WGT";
    *p = "MESS_SHOPINFO_GOLD";
    *p = "MESS_FORGE_COLOR";
    *p = "MMM_DECIDE";
    *p = "MMM_GOBACK";
}
void forgeOptionWindowDraw(MV* o, void* a) {
    f32 c, b, d, e;
/*P*/
    int v1;
    int b2;
    int b3;
    int ty;
    int x;
    int h;
    It* u;
    int y;
    int t1;
    int v2;
    LNode* n;
    int v3;
    int v4;
    int b1;
    int b4;
    int x2;
    LNode* sent;
/*E*/
    o->v5C(a);
    o->v18(a);
    x = o->tx;
    y = o->ty;
    h = o->a54;
    ty = (h - textLineHeightScaled(1.0f, -1)) >> 1;
    textWidthEscaped(1.0f, messageTextResolve("MESS_SHOPINFO_GOLD"), -1);
    u = o->a70;
    if (u->fl) v1 = u->a1e; else v1 = 0;
    b1 = u->s->a1c;
    o->v68(x, y, 0, "MP_POW", b1, v1, (s16)itemForgeMightCost(u, -1));
    y += o->a54;
    if (u->fl) v2 = u->a1f; else v2 = 0;
    b2 = u->s->a1d;
    o->v68(x, (s16)y, 1, "MP_HIT", b2, v2, (s16)itemForgeHitCost(u, -1));
    y += o->a54;
    if (u->fl) v3 = u->a20; else v3 = 0;
    b3 = u->s->a1f;
    o->v68(x, (s16)y, 2, "MP_CRIT", b3, v3, (s16)itemForgeCritCost(u, -1));
    y += o->a54;
    if (u->fl) v4 = u->a21; else v4 = 0;
    b4 = u->s->a1e;
    o->v68(x, (s16)y, 3, "MP_WGT", b4, v4, (s16)itemForgeWeightCost(u, -1));
    FLAGS(o, 3)
    gfxDrawBegin(5);
    gfxSetQuadPos(x, ty + 0x98);
    gfxSetColourPacked(kCol);
    gfxTextSetOffsetX(1, 2.0f);
    gfxAppendText(messageTextResolve("MESS_FORGE_COLOR"));
    gfxDrawEnd();
    {int v = o->v64(); forgeOptionWindowCoinRowDraw(x + 0x48, ((h - 0x13) >> 1) + 0x98, v, 0x10);}
    SCALE(-1.0f)
    t1 = (0x20 - textLineHeightScaled(1.0f, -1)) >> 1;
    forgeCaptionRuleAltDraw(x, 0xc4, 0x10);
    FLAGS(o, 3)
    SCALE(-0.5f)
    gfxDrawBegin(5);
    gfxSetColourPacked(*textColourGet(6));
    gfxTextSetOffsetX(1, 2.0f);
    x2 = x + 0x33;
    textDrawAligned(x2, t1 + 0xc4, 2, messageTextResolve("MMM_DECIDE"));
    gfxDrawEnd();
    SCALE(0.5f)
    t1 = (0x20 - textLineHeightScaled(1.0f, -1)) >> 1;
    forgeCaptionRuleDraw(x, 0xe5, 0x10);
    FLAGS(o, 3)
    SCALE(-0.5f)
    gfxDrawBegin(5);
    gfxSetColourPacked(*textColourGet(1));
    gfxTextSetOffsetX(1, 2.0f);
    textDrawAligned(x2, t1 + 0xe5, 2, messageTextResolve("MMM_GOBACK"));
    gfxDrawEnd();
    SCALE(0.5f)
    o->e[0].v2C(o->flags);
    o->e[1].v2C(o->flags);
    o->e[2].v2C(o->flags);
    o->e[3].v2C(o->flags);
    if ((s16)o->v34() == 4) {
        lbl_804CBF00 += 0.1f;
        if (lbl_804CBF00 > 1.0f) lbl_804CBF00 = 1.0f;
    } else {
        lbl_804CBF00 -= 0.1f;
        if (lbl_804CBF00 < 0.0f) lbl_804CBF00 = 0.0f;
    }
    if (u != NULL) {
        SCALE(-5.0f)
        o->a60->x = o->x0 + o->ix0;
        o->a60->y = o->y0 + o->iy0;
        o->a60->w = (s16)(o->ix1 - o->ix0) - 0x58;
        o->a60->h = 0x98;
        o->a60->a8 = o->a64;
        {
            f32 m[12];
            fn_8031292C(m, 1.0f, 1.0f, 1.0f);
            fn_803128E0(m, o->a64 + 0x10, 0.0f, 0.0f, -18.0f);
        }
        gActorSetRgb(o->a64, 0x80, 0x80, 0x80);
        CHAIN(o, sy, uiWindowChainAlpha, c, b, d, e)
        gActorSetAlpha(o->a64, 255.9f * lbl_804CBF00 * c);
        gActorPoseUpdate(o->a64);
        gfxStateBegin();
        gfxStateLoadTexture(0, (u16)(o->flags | 0x410));
        CHAIN(o, sy, uiWindowChainAlpha, e, d, b, c)
        gfxSetAlphaScale((u8)(255.99f * e));
        CHAIN(o, sz, uiWindowChainBrightness, e, d, b, c)
        gfxSetRgbScale((u8)(128.99f * e));
        gfxStateEnd();
        gfxDrawBegin(0xb);
        drawStateCallbackSet(shopPreviewModelDraw, o->a60);
        gfxDrawEnd();
        SCALE(5.0f)
    }
    SCALE(-2.0f)
    shopInfoPanelFrameDraw(o->tx >> 1, o->ty >> 1, (s16)(o->ix1 - o->ix0) - 0x58 - o->tx, 0x98 - o->ty, 255.9f * lbl_804CBF00, 0x10);
    SCALE(2.0f)
    {
        FnT ft;
        ft.f = lbl_8038F7A4;
        ft.arg = a;
        sent = &o->a44;
        forEach((n = o->a44.next), sent, ft);
    }
}
}
