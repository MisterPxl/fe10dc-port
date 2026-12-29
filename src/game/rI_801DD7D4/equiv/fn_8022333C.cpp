#include "game/names.h"
/* eduUnitListDrawCursor: draw of a vertical menu's cursor (eased towards the selected row) and, when a second
   selection is pinned, a dimmed cursor on that row. */
#include "game/rI_801DD7D4/types.h"
#pragma auto_inline off
extern "C" {
void gfxStateBegin(void);
void gfxStateEnd(void);
void gfxDepthAdd(f32);
void gfxSetRgbScale(int);
int textLineHeightScaled(f32, int);
void cursorArrowBounceDraw(int, int, int);
int fn_8028DB44(int);
}
#if TARGET_PC
struct Nd { u8 p[8]; FE10_P32(void) x8; };
#else
struct Nd { u8 p[8]; void* x8; };
#endif
#if TARGET_PC
struct Ctx { u8 p[0x2d]; u8 x2d, x2e; u8 p2f[5]; int x34; FE10_P32(Nd) x38; };
#else
struct Ctx { u8 p[0x2d]; u8 x2d, x2e; u8 p2f[5]; int x34; Nd* x38; };
#endif
#if TARGET_PC
class Menu { public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18(Ctx* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18, a0); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } int v38() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); } int v3C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); }
    int v40(int a0, int a1, int a2, int a3, int a4) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x40, a0, a1, a2, a3, a4); }
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2];
    f32 sx, sy, sz; u32 flags; FE10_P32(void) parent; u8 p40[0xc]; u8 a4c, a4d; u8 p4e[2]; s16 sel, pin; s16 cx, cy; s16 rowH;
};
#else
class Menu { public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(Ctx*); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(); virtual int v38(); virtual int v3C();
    virtual int v40(int, int, int, int, int);
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2];
    f32 sx, sy, sz; u32 flags; void* parent; u8 p40[0xc]; u8 a4c, a4d; u8 p4e[2]; s16 sel, pin; s16 cx, cy; s16 rowH;
};
#endif
static inline void* front(Ctx* c) { if (c->x34 != 0) return c->x38->x8; return 0; }
static inline BOOL active(Menu* o, Ctx* c) {
    BOOL r = FALSE;
    BOOL b = FALSE;
    if (c->x2d != 0 || c->x2e != 0) b = TRUE;
    if (!b) {
        if (front(c) == o) r = TRUE;
    }
    return r;
}
static inline int gx(Menu* o) { return o->tx; }
#if TARGET_PC   /* mouse pointing (port/rvl-extra/mouse.cpp): the row under the mouse, set by the input step
                   eduUnitListMoveCursor (the only class with this draw: the skill list, rows = skillTableCountRestricted) */
extern "C" int skillTableCountRestricted(void*);
extern "C" int fe10_mouse_rows(int x0, int y0, int w, int rh, int vis, const float* m60);
extern "C" void fe10_mouse_grid_defer(const void* o, int t);
extern "C" f32* drawStateMatrixGet(f32*);
static void mouseRows(Menu* o) {
    u8* l = (u8*)fe10_p32(*(u32*)((u8*)o + 0x5c));
    int n = l ? (u8)skillTableCountRestricted(l + 0x12c) : 0;
    int t = fe10_mouse_rows(o->tx, o->ty, o->ix1 - o->ix0, o->rowH, n, drawStateMatrixGet(0));
    if (t >= 0 && t != o->sel) fe10_mouse_grid_defer(o, t);
}
#endif
extern "C" void eduUnitListDrawCursor(Menu* o, Ctx* c) {
    s16 rowH;
    int x;
    s16 y;
    o->v18(c);
    if (o->sel >= 0) {
        s16 cx;
        rowH = o->rowH;
        cx = o->cx;
        y = o->sel * rowH + o->ty;
        x = gx(o);
        if ((cx == -0x8000 && o->cy == -0x8000) || (fn_8028DB44(cx - x) <= 1 && fn_8028DB44(o->cy - y) <= 1)) {
            o->cx = x;
            o->cy = y;
        } else {
            o->cx = (cx + x + 1) >> 1;
            o->cy = (y + o->cy + 1) >> 1;
        }
        if (o->a4c) {
            BOOL act = active(o, c);
#if TARGET_PC
            if (act) mouseRows(o);
#endif
            s16 h;
            gfxStateBegin();
            gfxDepthAdd(-2.0f);
            gfxStateEnd();
            h = o->rowH;
            cursorArrowBounceDraw(o->cx, o->cy + ((h - textLineHeightScaled(1.0f, -1)) >> 1), act);
            gfxStateBegin();
            gfxDepthAdd(1.0f);
            gfxStateEnd();
            o->v40(0, y, (s16)(o->ix1 - o->ix0), rowH, act);
        }
    }
    if (o->a4d) {
        s16 y2;
        s16 h;
        int d;
        o->v18(c);
        gfxStateBegin();
        gfxDepthAdd(-1.0f);
        gfxStateEnd();
        y2 = o->pin * rowH + o->ty;
        h = o->rowH;
        d = (h - textLineHeightScaled(1.0f, -1)) >> 1;
        gfxStateBegin();
        gfxSetRgbScale(0x40);
        gfxStateEnd();
        cursorArrowBounceDraw((s16)x, y2 + d, 0);
        gfxStateBegin();
        gfxSetRgbScale(0x80);
        gfxStateEnd();
    }
}
