#include "game/names.h"
/* uiGridCursorMove: d-pad navigation of a scrolling item grid (wraps on a fresh press, scrolls a row
   at a time and starts the row-scroll animation), then updates the scroll bar.
   The same body, for a class whose grid fields sit 4 bytes later, is uiGridCursorPadMove (see equiv/fn_80224554.cpp). */
#include "game/rI_801DD7D4/types.h"
#pragma auto_inline off
extern "C" {
void soundSfxStart(const char*, f32);
void uiPagedWindowSetPage(void*, int);
extern char lbl_8036EEE0[];
}
#if TARGET_PC
class Pad { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); } void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } int v3C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); } int v48() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x48); } };
#else
class Pad { public: virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34(); virtual void v38(); virtual int v3C(); virtual void v40(); virtual void v44(); virtual int v48(); };
#endif
extern "C" Pad* lbl_804CB5B8;
#if TARGET_PC
class Grid { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); } void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void v3C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); } void v48() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x48); } int v4C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x4C); }
    u8 p4[0x48]; FE10_P32(void) bar; u8 p50[2]; s16 cur; u8 p54[6]; s16 top; s16 cols; s16 rowH; f32 scroll; u8 p64[0xc]; int n; };
#else
class Grid { public: virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44(); virtual void v48(); virtual int v4C();
    u8 p4[0x48]; void* bar; u8 p50[2]; s16 cur; u8 p54[6]; s16 top; s16 cols; s16 rowH; f32 scroll; u8 p64[0xc]; int n; };
#endif
#define SND soundSfxStart(lbl_8036EEE0 + 0xa, 0.0f)
#if TARGET_PC   /* mouse pointing (port/rvl-extra/mouse.cpp): the cell the draw (unitListWindowDrawCursor) found under the
                   mouse is set here, in the input step, so the screen sees the cursor move (unit/item panels) */
extern "C" int fe10_mouse_grid_take(const void* o);
extern "C" void gridCursorToCellScrolling(void*, int);
#define MOUSE_TAKE(o) { int t_ = fe10_mouse_grid_take(o); if (t_ >= 0 && t_ != o->cur) { gridCursorToCellScrolling(o, t_); SND; } }
#else
#define MOUSE_TAKE(o)
#endif
#define BODY(T, FN) \
extern "C" void FN(T* o) { \
    MOUSE_TAKE(o) \
    int vis = o->v4C(); \
    s16 cols = o->cols; \
    int m1 = cols - 1; \
    s16 n = o->n; \
    s16 rows = (n + m1) / cols; \
    s16 row; \
    s16 col; \
    if ((s16)vis > rows) vis = rows; \
    { \
        int q = o->cur / cols; \
        row = q; \
        col = o->cur - q * cols; \
    } \
    if (!inputBlocked()) { \
        int held = lbl_804CB5B8->v3C(); \
        int trig = lbl_804CB5B8->v48(); \
        s16 old = ((const T*)o)->cur; \
        if (cols > 1) { \
            int rem = n - row * cols; \
            if (rem > cols) rem = cols; \
            if (held & 0x100001) { \
                if (col > 0) { \
                    o->cur--; \
                } else if (held == trig) { \
                    o->cur = rem + o->cur - 1; \
                } \
            } else if (held & 0x200002) { \
                rem--; \
                if (col < rem) { \
                    o->cur++; \
                } else if (held == trig) { \
                    o->cur -= rem; \
                } \
            } \
        } \
        if ((s16)(int)o->scroll == 0) { \
            if (held & 0x800008) { \
                if (row == 0) { \
                    if (held == trig) { \
                        int d; \
                        o->cur += (rows - 1) * cols; \
                        d = rows - (s16)vis; \
                        o->top = d > 0 ? d : 0; \
                        if (o->cur > n - 1) o->cur = n - 1; \
                    } \
                } else { \
                    s16 c = o->cur -= cols; \
                    if (c > m1) { \
                        s16 r = c / cols; \
                        if (r - o->top == 0) { \
                            o->top--; \
                            o->scroll = -o->rowH; \
                        } \
                    } \
                } \
            } else if (held & 0x400004) { \
                if (row == rows - 1) { \
                    if (held == trig) { \
                        int k = (rows - 1) * cols; \
                        o->cur -= k; \
                        o->top = 0; \
                    } \
                } else { \
                    s16 r; \
                    o->cur += cols; \
                    if (o->cur > n - 1) o->cur = n - 1; \
                    r = o->cur / cols; \
                    if (r < rows - 1 && (s16)vis - 1 == r - o->top) { \
                        o->top++; \
                        o->scroll = o->rowH; \
                    } \
                } \
            } \
        } \
        if (old != o->cur) SND; \
    } \
    uiPagedWindowSetPage(o->bar, (s16)(o->top * o->rowH - (int)o->scroll)); \
}
BODY(Grid, uiGridCursorMove)
