#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#include "game/rI_801DD7D4/rlist.h"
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
void gfxSetRgbScale(int);
void gfxSetAlphaScale(int);
void gfxClearStateCallback(void);
int textLineHeightScaled(f32, int);
const char* messageTextResolve(const char*);
int textWidthEscaped(f32, const char*, int);
void textDrawFormattedSimple(int, int, int, const char*, ...);
void gfxDrawBegin(int);
void gfxTextSetOffsetX(int, f32);
void gfxDrawEnd(void);
void gfxSetQuadPos(f32, f32);
void gfxSetColourPacked(C4);
void gfxAppendText(const char*);
#if TARGET_PC
void drawStateCallbackSet(const void*, const void*);   /* host definition takes pointers (rJ fn_8007DEE4.cpp) */
#else
void drawStateCallbackSet(void*, void*);
#endif
u8 itemSlotMight(void*);
u8 itemSlotHit(void*);
u8 itemSlotCrit(void*);
u8 itemSlotWeight(void*);
u32* uiNodeMapPoint(void*, s16*, s16*);
void fn_8031292C(void*, f32, f32, f32);
void fn_803128E0(void*, void*, f32, f32, f32);
void gActorSetRgb(void*, int, int, int);
void gActorSetAlpha(void*, int);
void gActorPoseUpdate(void*);
f32 uiWindowChainAlpha(void*);
f32 uiWindowChainBrightness(void*);
void shopPreviewModelDraw(void* p);
extern char lbl_80371974[];
typedef void (RObj::*MF)(int);
struct FnT { MF f; int arg; };
extern MF lbl_8038F77C;
struct Slot { int a0; int a4; int a8; };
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
#if TARGET_PC
class MV { public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18, a0); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } int v38() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); } int v3C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); }
    int v40() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x40); } int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); } int v48() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x48); } int v4C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x4C); } int v50() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x50); } int v54() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x54); } int v58() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x58); } int v5C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x5C); } int v60(int a0, int a1, const char* a2, int a3) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x60, a0, a1, a2, a3); }
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2]; f32 sx, sy, sz; u32 flags; FE10_P32(N3) parent; int a40; FE10_P32(LNode) a44; FE10_P32(LNode) a48; u8 p4c[8]; s16 a54; u8 p56[2]; s16 a58, a5a, a5c, a5e; FE10_P32(Sci) a60; FE10_P32(u8) a64; u8 p68[4]; FE10_P32(u8) a6c; u8 a70[0x28]; int a98;
};
#else
class MV { public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(void*); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(); virtual int v38(); virtual int v3C();
    virtual int v40(); virtual int v44(); virtual int v48(); virtual int v4C(); virtual int v50(); virtual int v54(); virtual int v58(); virtual int v5C(); virtual int v60(int, int, const char*, int);
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2]; f32 sx, sy, sz; u32 flags; N3* parent; int a40; LNode* a44; LNode* a48; u8 p4c[8]; s16 a54; u8 p56[2]; s16 a58, a5a, a5c, a5e; Sci* a60; u8* a64; u8 p68[4]; u8* a6c; u8 a70[0x28]; int a98;
};
#endif
static inline FnT forEach(LNode* n, LNode* e, FnT f) {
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
static inline void setR(MV* o, s16 a, s16 b, s16 c, s16 d) { o->a58 = a; o->a5a = b; o->a5c = c; o->a5e = d; }
void shopGridWindowDraw(MV* o, void* c) {
    f32 e, d, b, a;
    int col;
    int y;
    s16 x;
    int sel;
    int k;
    const char* base;
    LNode* sent;
    int rh;
    int yo;
    Slot* s;
    s16 yy;
    s16 w;
    int off;
    int i;
    const char* str;
    s16 sw;
    const char* s2;

    o->v5C();
    o->v18(c);
    yo = (0x20 - textLineHeightScaled(1.0f, -1)) >> 1;
    gfxStateBegin();
    gfxDepthAdd(-1.0f);
    gfxStateLoadTexture(0, (u16)(o->flags | 3));
    gfxStateEnd();
    s = (Slot*)(o->a6c + o->a98 * 0x78);
    sel = o->v34();
    y = yo + 0xc;
    k = 0;
    base = lbl_80371974;
    for (i = 0; i < 10; i++, s++) {
        if (s->a8 != 0) {
            col = 0;
            if ((s16)k++ == (s16)sel) col = 0x1d;
#if TARGET_PC
            str = messageTextResolve((const char*)fe10_p32(fe10_ld32_fd(&s->a4)));   /* file data or DOL default */
#else
            str = messageTextResolve((const char*)s->a4);
#endif
            textDrawFormattedSimple((0x5f - (s16)textWidthEscaped(1.0f, str, -1)) >> 1, (s16)y, col, base + 0x93, str);
            y += 0x1c;
        }
    }
    x = o->tx + 0x65;
    yy = o->ty + 0x3a;
    w = (s16)(o->ix1 - o->ix0) - 0x65 - o->tx * 2;
    rh = o->a54;
    off = (rh - textLineHeightScaled(1.0f, -1)) >> 1;
    s2 = messageTextResolve(lbl_80371974 + 0x98);
    sw = textWidthEscaped(1.0f, s2, -1);
    gfxDrawBegin(5);
    gfxSetQuadPos((f32)(x + ((w - sw) >> 1)), (f32)(yy + off));
    {
        C4 col = {0xa2, 0x7a, 0x5c, 0xff};
        gfxSetColourPacked(col);
    }
    gfxTextSetOffsetX(1, 2.0f);
    gfxAppendText(s2);
    gfxDrawEnd();
    yy += o->a54;
    o->v60(x, yy, lbl_80371974 + 0xb1, itemSlotMight(o->a70));
    yy += o->a54;
    o->v60(x, yy, lbl_80371974 + 0xb8, itemSlotHit(o->a70));
    yy += o->a54;
    o->v60(x, yy, lbl_80371974 + 0xbf, itemSlotCrit(o->a70));
    yy += o->a54;
    o->v60(x, yy, lbl_80371974 + 0xc7, itemSlotWeight(o->a70));
    setR(o, 0x65, 0, o->ix1 - o->ix0, o->ty + 0x3a);
    uiNodeMapPoint(o, &o->a58, &o->a58);
    uiNodeMapPoint(o, &o->a5c, &o->a5c);
    gfxStateBegin();
    gfxStateEnd();
    o->a60->x = o->x0 + o->ix0 + 0x65;
    o->a60->y = o->y0 + o->iy0;
    o->a60->w = (s16)(o->ix1 - o->ix0) - 0x65;
    o->a60->h = o->ty + 0x3a;
    o->a60->a8 = o->a64;
    {
        f32 m[12];
        fn_8031292C(m, 1.0f, 1.0f, 1.0f);
        fn_803128E0(m, o->a64 + 0x10, 0.0f, 0.0f, -10.0f);
    }
    gActorSetRgb(o->a64, 0x80, 0x80, 0x80);
    CHAIN(o, sy, uiWindowChainAlpha, a, b, d, e)
    gActorSetAlpha(o->a64, (u8)(255.99f * a));
    gActorPoseUpdate(o->a64);
    gfxStateBegin();
    gfxStateLoadTexture(0, (u16)(o->flags | 0x410));
    CHAIN(o, sy, uiWindowChainAlpha, e, d, b, a)
    gfxSetAlphaScale((u8)(255.99f * e));
    CHAIN(o, sz, uiWindowChainBrightness, e, d, b, a)
    gfxSetRgbScale((u8)(128.99f * e));
    gfxStateEnd();
    gfxDrawBegin(0xb);
    drawStateCallbackSet(shopPreviewModelDraw, o->a60);
    gfxDrawEnd();
    gfxStateBegin();
    gfxClearStateCallback();
    gfxStateEnd();
    {
        FnT g;
        g.f = lbl_8038F77C;
        g.arg = (int)c;
        sent = (LNode*)&o->a44;
        forEach(o->a48, sent, g);
    }
}
}
