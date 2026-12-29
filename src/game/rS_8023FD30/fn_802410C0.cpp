#include "game/names.h"
#include "game/rS_8023FD30/types.h"
/* List window update: smoothed cursor box and input. */
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
struct Input { u8 pad[0x2D]; u8 a; u8 b; u8 pad2[5]; int has; struct Input_cur_t { u8 pad[8]; FE10_P32(void) obj; }; FE10_P32(Input_cur_t) cur; };
#else
struct Input { u8 pad[0x2D]; u8 a; u8 b; u8 pad2[5]; int has; struct { u8 pad[8]; void* obj; }* cur; };
#endif
#if TARGET_PC
class Pad {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); }
    void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } u32 v3C() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); } u32 v48() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x48); }
};
#else
class Pad {
public:
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual u32 v3C(); virtual void v40(); virtual void v44(); virtual u32 v48();
};
#endif
struct LW;
#if TARGET_PC
class LWV {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v18(void* a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18, a0); }
};
#else
class LWV {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18(void*);
};
#endif
#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct LW {
    FE10_P32(void) vt;
    u8 pad04[0x12 - 4];
    s16 v12, v14, v16, v18;
    u8 pad1A[4];
    s16 x, y;
    u8 pad22[0x50 - 0x22];
    FE10_P32(void) scr;
    u8 v54;
    u8 pad55;
    s16 cursor;
    s16 bx, by;
    s16 top;
    u8 pad5E[2];
    f32 scroll;
    u8 pad64[8];
    int count;
};
#else
struct LW {
    void* vt;
    u8 pad04[0x12 - 4];
    s16 v12, v14, v16, v18;
    u8 pad1A[4];
    s16 x, y;
    u8 pad22[0x50 - 0x22];
    void* scr;
    u8 v54;
    u8 pad55;
    s16 cursor;
    s16 bx, by;
    s16 top;
    u8 pad5E[2];
    f32 scroll;
    u8 pad64[8];
    int count;
};
#endif
extern "C" {
extern u32 lbl_804CB700;
extern Pad* lbl_804CB5B8;
extern char lbl_80372780[];
int fn_8028DB44(int);
void gfxStateBegin(void);
void gfxStateEnd(void);
void gfxDepthAdd(f32);
void gfxClearStateCallback(void);
void gfxSetRgbScale(int);
int textLineHeightScaled(int, f32);
void cursorArrowBounceDraw(int, int, int);
void captionLabelDraw(int, int, int, int, int, int, int);
void soundSfxStart(const char*, f32);
void uiPagedWindowSetPage(void*, s16);
}
static inline s16 gx(LW* w) { return w->bx; }
#if TARGET_PC   /* mouse pointing (port/rvl-extra/mouse.cpp): the visible row under the mouse (rows of 0x1E,
                   7 shown); the input step conversationListMoveCursor sets it */
extern "C" int fe10_mouse_rows(int x0, int y0, int w, int rh, int vis, const float* m60);
extern "C" void fe10_mouse_grid_defer(const void* o, int t);
extern "C" int fe10_mouse_grid_take(const void* o);
extern "C" f32* drawStateMatrixGet(f32*);
#endif
static inline int gi(LW* w) { return w->bx; }
extern "C" {
void conversationListDrawCursor(LW* w, Input* in) {
    /*P*/
    int tx;
    int cw;
    int bx;
    int on;
    s16 ty;
/*E*/
    ((LWV*)w)->v18(in);
    s16 r = w->cursor - w->top; s16 wd = w->v16 - w->v12; bx = gi(w); tx = w->x; wd = wd - 0x40; int m = r * 0x1E; cw = (s16)(wd + tx); ty = (s16)(m + w->y);
    if (bx == -0x8000 && w->by == -0x8000 || fn_8028DB44(bx - tx) <= 1 && fn_8028DB44(w->by - ty) <= 1) {
        w->bx = tx;
        w->by = ty;
    } else {
        w->bx = (bx + tx + 1) >> 1;
        w->by = (ty + w->by + 1) >> 1;
    }
    if (w->v54 != 0 && w->count != 0) {
        on = 0;
        int t = 0;
        if (in->a != 0 || in->b != 0) {
            t = 1;
        }
        if (t == 0) {
            void* o = in->has ? in->cur->obj : 0;
            if (o == w) {
                on = 1;
            }
        }
#if TARGET_PC
        if (on && (s16)(int)w->scroll == 0) {
            int vis = w->count - w->top; if (vis > 7) vis = 7;
            int k = fe10_mouse_rows(w->x, w->y, (s16)(w->v16 - w->v12) - 0x40, 0x1E, vis, drawStateMatrixGet(0));
            if (k >= 0 && w->top + k != w->cursor) fe10_mouse_grid_defer(w, w->top + k);
        }
#endif
        gfxStateBegin();
        gfxDepthAdd(-2.0f);
        gfxStateEnd();
        int h = (0x1E - textLineHeightScaled(-1, 1.0f)) >> 1; cursorArrowBounceDraw(w->bx, w->by + h, on);
        gfxStateBegin();
        gfxDepthAdd(3.0f);
        gfxStateEnd();
        captionLabelDraw((cw >> 1) + (tx - w->x), ty + 0xF, cw, 0x17, 0x19, 0x33, on);
    }
    gfxStateBegin();
    gfxClearStateCallback();
    gfxSetRgbScale(0x80);
    gfxStateEnd();
}
static inline s16 smin(s16 a, s16 b) { s16 r = b; if (a < b) r = a; return r; }
static inline int imin(int a, int b) { int r = b; if (a < b) r = a; return r; }
static inline int imin2(const s16& a, const s16& b) { if (a < b) return a; return b; }
static inline const s16& rmin(const s16& a, const s16& b) { return a < b ? a : b; }
static inline BOOL inputBlocked() {
    BOOL r = 0;
    u32 a = *(volatile u32*)&lbl_804CB700;
    u32 b = *(volatile u32*)&lbl_804CB700;
    if ((a & 0x10) && !(b & 0x20)) r = 1;
    return r;
}
void conversationListMoveCursor(LW* w) {
    /*P*/
    u32 hold;
    s16 cur;
    s16 v;
    s16 n;
/*E*/
#if TARGET_PC
    { int t = fe10_mouse_grid_take(w); if (t >= 0 && t < w->count && t != w->cursor && (s16)(int)w->scroll == 0) { w->cursor = t; soundSfxStart(lbl_80372780 + 0x9A, 0.0f); } }
#endif
    n = w->count;
    v = 7; if (n < 7) v = n;
    cur = w->cursor;
    if (!inputBlocked()) {
        hold = lbl_804CB5B8->v3C();
        u32 rep = lbl_804CB5B8->v48();
        s16 old = w->cursor;
        if ((s16)(int)w->scroll == 0) {
            if ((hold & 0x00800008)) {
                if (cur == 0) {
                    if ((int)hold == (int)rep) {
                        int d;
                        int k = n - v;
                        int last = n - 1;
                        d = old + last;
                        w->cursor = d;
                        w->top = k > 0 ? k : 0;
                        if ((s16)d > last) {
                            w->cursor = last;
                        }
                    }
                } else {
                    int t; s16 c = old - 1; w->cursor = old - 1; if (c > 0) { t = w->top; if (c - t == 0) {w->scroll = -30.0f; w->top = t - 1;} }
                }
            } else if (hold & 0x00400004) {
                int last = n - 1;
                if (cur == last) {
                    if ((int)hold == (int)rep) {
                        w->cursor = old - last;
                        w->top = 0;
                    }
                } else {
                    w->cursor = old + 1;
                    if (w->cursor > last) {
                        w->cursor = last;
                    }
                    if (w->cursor < last) {
                        if (v - 1 == w->cursor - w->top) {w->scroll = 30.0f; w->top++;}
                    }
                }
            }
        }
        if (old != w->cursor) {
            soundSfxStart(lbl_80372780 + 0x9A, 0.0f);
        }
    }
    uiPagedWindowSetPage(w->scr, w->top * 0x1E - (int)w->scroll);
}
}
