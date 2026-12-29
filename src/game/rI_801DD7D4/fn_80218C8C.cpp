#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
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
int textLineHeightScaled(f32, int);
const char* messageTextResolve(const char*);
int textWidthEscaped(f32, const char*, int);
void textDrawFormattedSized(f32, f32, int, int, int, int, int, const char*, ...);
void gfxDrawBegin(int);
void gfxTextSetOffsetX(int, f32);
void textDrawNumberAligned(int, int, int, int, int);
void gfxDrawEnd(void);
C4* textColourGet(int);
void gfxSetColourPacked(C4);
void textDrawAligned(int, int, int, const char*);
void gfxTextSetOffsetXColour(int, void*, f32);
void frameDrawWithBorder(int, int, int, int);
void scrollListRowFrameDraw(int, int, int, int);
int fn_8028DB44(int);
void cursorArrowBounceDraw(int, int, int);
extern char lbl_80371974[];
extern int lbl_804CAA68;
#if TARGET_PC
class LW { public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18, a0); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C, a0); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } s16 v34() { return fe10_vcall_vt<s16>(this, this->fe10_vt, 0x34); } int v38() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); } int v3C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); }
    int v40() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x40); } int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); } int v48() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x48); } int v4C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x4C); } int v50() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x50); } int v54() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x54); } int v58() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x58); } int v5C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x5C); } int v60() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x60); } int v64() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x64); }
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2]; f32 sx, sy, sz; u32 flags; u8 p3c[0x14]; s16 a50, a52, rowH;
};
#else
class LW { public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(void*); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(int); virtual int v30(); virtual s16 v34(); virtual int v38(); virtual int v3C();
    virtual int v40(); virtual int v44(); virtual int v48(); virtual int v4C(); virtual int v50(); virtual int v54(); virtual int v58(); virtual int v5C(); virtual int v60(); virtual int v64();
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2]; f32 sx, sy, sz; u32 flags; u8 p3c[0x14]; s16 a50, a52, rowH;
};
#endif
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
struct Ctx { u8 p[0x2d]; u8 a2d; u8 a2e; u8 p2f[5]; int a34; struct Ctx_a38_t { u8 p[8]; FE10_P32(void) a8; }; FE10_P32(Ctx_a38_t) a38; };
#else
struct Ctx { u8 p[0x2d]; u8 a2d; u8 a2e; u8 p2f[5]; int a34; struct { u8 p[8]; void* a8; }* a38; };
#endif
static inline int mn(const int& a, const int& b) { return *(b < a ? &b : &a); }
void statRowDraw(LW* o, int x, int y, s8 k, const char* name, int n, int d, int e) {
/*P*/
    s16 w;
    s16 h;
    int off;
    int ty;
    int rx;
    const char* s;
    s16 sw;
/*E*/
    w = o->ix1 - o->ix0;
    h = o->rowH;
    off = (h - textLineHeightScaled(1.0f, -1)) >> 1;
    s = messageTextResolve(lbl_80371974 + 0xce);
    sw = textWidthEscaped(1.0f, s, -1);
    gfxStateBegin();
    gfxStateLoadTexture(0, (u16)(o->flags | 3));
    gfxStateEnd();
    ty = y + off;
    textDrawFormattedSized(1.0f, 0.0f, (s16)(x + 8), (s16)ty, 0x1d, 1, 0, messageTextResolve(name));
    gfxDrawBegin(5);
    gfxTextSetOffsetX(1, 2.0f);
    textDrawNumberAligned(x + 0x80, ty, 0, 0, n);
    gfxDrawEnd();
    gfxDrawBegin(5);
    gfxSetColourPacked(*textColourGet(0x1e));
    rx = x + w;
    textDrawAligned(rx - o->tx, ty, 0, s);
    gfxDrawEnd();
    gfxDrawBegin(5);
    {
        int ci = 0x1f;
        if (e > 0) ci = 0x23;
        gfxSetColourPacked(*textColourGet(ci));
    }
    gfxTextSetOffsetXColour(1, textColourGet(0x2a), 1.0f);
    textDrawNumberAligned(rx - o->tx - sw - 3, ty, 0, 0, e);
    gfxDrawEnd();
    gfxDrawBegin(5);
    gfxTextSetOffsetX(1, 2.0f);
    gfxSetColourPacked(*textColourGet((u8)(d > 0 ? 4 : (d < 0 ? 3 : 1))));
    {
        int t = n + d;
        switch (k) {
        case 0: if (t < 1) t = 1; break;
        case 1: if (t < 1) t = 1; break;
        case 2: if (t < 0) t = 0; break;
        case 3: if (t < 1) t = 1; break;
        }
        textDrawNumberAligned(x + 0xdc, ty, 0, 0, mn(t, lbl_804CAA68));
    }
    gfxDrawEnd();
    gfxStateBegin();
    gfxDepthAdd(0.1f);
    gfxStateEnd();
    frameDrawWithBorder((s16)(x + 0xa8), (s16)(y + ((h - 0x1a) >> 1)), o->v34() == k, 0x10);
    gfxStateBegin();
    gfxDepthAdd(-0.1f);
    gfxStateEnd();
    scrollListRowFrameDraw(x, (s16)(y + h - 0xa), 0x88, 0x10);
}
static inline BOOL ctxBusy(Ctx* c) { BOOL b = FALSE; if (c->a2d != 0 || c->a2e != 0) b = TRUE; return b; }
static inline void* ctxTop(Ctx* c) { return c->a34 != 0 ? c->a38->a8 : NULL; }
#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct E28 { FE10_P32(void) vt; u8 p4[8]; u8 ac; u8 pd; s16 x, y, z; u8 p14[0x14]; };
#else
struct E28 { void* vt; u8 p4[8]; u8 ac; u8 pd; s16 x, y, z; u8 p14[0x14]; };
#endif
#if TARGET_PC
class EV { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C(u32 a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C, a0); } };
#else
class EV { public: virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(u32); };
#endif
struct LE { u8 p[0x118]; E28 e[4]; };
void forgeOptionWindowDrawCursor(LW* o, Ctx* c) {
/*P*/
    int x1;
    int sel;
    int x0;
    s16 hh;
    s16 tx;
    s16 ax;
    s16 ay;
    s16 y;
    s16 h;
    int i;
    s16 yy;
/*E*/
    LE* l = (LE*)o;
    o->v18(c);
    h = o->rowH;
    i = ((VO0N*)o)->v34();
    tx = o->tx;
    y = o->ty;
    switch ((s16)i) {
    case 0: case 1: case 2: case 3:
        y += i * h;
        break;
    case 4: y = 0x98; break;
    case 5: y = 0xc4; break;
    case 6: y = 0xe5; break;
    }
    ax = o->a50;
    if (ax == -0x8000 || (ay = o->a52) == -0x8000 || (fn_8028DB44(ax - tx) <= 1 && fn_8028DB44(ay - y) <= 1)) {
        o->a50 = tx;
        o->a52 = y;
    } else {
        o->a50 = (ax + tx + 1) >> 1;
        o->a52 = (y + o->a52 + 1) >> 1;
    }
    if (((VO0N*)o)->v3C() != 0) {
        sel = 0;
        if (!ctxBusy(c)) { if (ctxTop(c) == o) sel = 1; }
#if TARGET_PC   /* mouse pointing (port/rvl-extra/mouse.cpp): forge tuning rows Mt/Hit/Crit/Wt, Color, OK, Return;
                   the arrows step the value, a colour swatch picks the colour; set in the input step forgeEditorInput */
        if (sel) {
            extern int fe10_mouse_point(float* x, float* y, const float* m60);
            extern void fe10_mouse_grid_defer(const void* o, int t);
            extern void fe10_mouse_step(int dir);
            extern void fe10_mouse_confirm(void);
            extern f32* drawStateMatrixGet(f32*);
            float mx, my;
            int mr = fe10_mouse_point(&mx, &my, drawStateMatrixGet(0));
            if (mr) {
                static const s16 ry[3] = {0x98, 0xc4, 0xe5};
                int r = -1, k;
                if (mx >= o->tx - 24 && mx < o->tx + (o->ix1 - o->ix0)) {
                    for (k = 0; k < 4; k++) if (my >= o->ty + k * h && my < o->ty + (k + 1) * h) r = k;
                    for (k = 0; k < 3; k++) if (my >= ry[k] - 6 && my < ry[k] + h - 6) r = 4 + k;
                }
                extern void fe10_mouse_log(const char* what, int a, int b, int c, int d);
                fe10_mouse_log("forge x,y,row,ty", (int)mx, (int)my, r, o->ty);
                if (r >= 0) fe10_mouse_grid_defer(o, r);
                if (mr == 2 && r >= 0 && r < 4) {
                    if (mx >= 0xb2 - 16 && mx < 0xb2 + 16) fe10_mouse_step(-1);
                    else if (mx >= 0xf2 - 16 && mx < 0xf2 + 16) fe10_mouse_step(1);
                } else if (mr == 2 && r == 4) {
                    int q = (int)(mx - (o->tx + 0x4d) + 7 + 140) / 14 - 10;
                    if (q >= 0 && q < 12) fe10_mouse_grid_defer((u8*)o + 0x74, q);
                } else if (mr == 2 && r >= 5) fe10_mouse_confirm();
            }
        }
#endif
        gfxStateBegin();
        gfxDepthAdd(-2.0f);
        gfxStateEnd();
        {
            hh = o->rowH;
            cursorArrowBounceDraw(o->a50, o->a52 + ((hh - textLineHeightScaled(1.0f, -1)) >> 1), sel);
        }
    }
    gfxStateBegin();
    gfxSetRgbScale(0x80);
    gfxStateEnd();
    {
        { int m = h * i; yy = m + o->ty; }
        switch ((s16)i) {
        case 0: case 1: case 2: case 3: {
            int cy = yy + (h >> 1);
            l->e[0].ac = 1;
            l->e[1].ac = 1;
            l->e[2].ac = 0;
            l->e[3].ac = 0;
            l->e[0].x = 0xb2; l->e[0].y = cy; l->e[0].z = 0;
            l->e[1].x = 0xf2; l->e[1].y = cy; l->e[1].z = 0;
            break;
        }
        case 4: {
            l->e[0].ac = 0;
            l->e[1].ac = 0;
            l->e[2].ac = 1;
            l->e[3].ac = 1;
            x0 = o->tx;
            l->e[3].x = x0 + ((VO0N*)o)->v64() * 0xe + 0x4d;
            l->e[3].y = 0x98;
            l->e[3].z = 0;
            x1 = o->tx;
            l->e[2].x = x1 + ((VO0N*)o)->v64() * 0xe + 0x4d;
            l->e[2].y = h + 0x98;
            l->e[2].z = 0;
            break;
        }
        default:
            l->e[0].ac = 0;
            l->e[1].ac = 0;
            l->e[2].ac = 0;
            l->e[3].ac = 0;
            break;
        }
    }
    ((EV*)&l->e[0])->v2C(o->flags);
    ((EV*)&l->e[1])->v2C(o->flags);
    ((EV*)&l->e[2])->v2C(o->flags);
    ((EV*)&l->e[3])->v2C(o->flags);
}
}
