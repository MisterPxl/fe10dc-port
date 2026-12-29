#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
extern "C" {
void gfxStateBegin(void);
void gfxStateEnd(void);
void gfxDepthAdd(f32);
void gfxSetRgbScale(int);
void gfxClearStateCallback(void);
int textLineHeightScaled(f32, int);
void cursorArrowBounceDraw(int, int, int);
int fn_8028DB44(int);
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
struct Ctx { u8 p[0x2d]; u8 x2d, x2e; u8 p2[5]; int x34; struct Ctx_x38_t { u8 p[8]; FE10_P32(void) x8; }; FE10_P32(Ctx_x38_t) x38; };
#else
struct Ctx { u8 p[0x2d]; u8 x2d, x2e; u8 p2[5]; int x34; struct { u8 p[8]; void* x8; }* x38; };
#endif
#if TARGET_PC
struct GV { uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18(void* a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18, a0); } void v1c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); } void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void v3c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void v40(int a0, int a1, int a2, int a3, int a4) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40, a0, a1, a2, a3, a4); } int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); } void v48() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x48); } void v4c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x4C); } void v50() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x50); } void v54() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x54); } void v58(int a0, int a1, int a2, int a3, int a4) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x58, a0, a1, a2, a3, a4); } void v5c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x5C); } void v60(void* a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x60, a0); } };
#else
struct GV { virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14(); virtual void v18(void*); virtual void v1c(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c(); virtual void v40(int, int, int, int, int); virtual int v44(); virtual void v48(); virtual void v4c(); virtual void v50(); virtual void v54(); virtual void v58(int, int, int, int, int); virtual void v5c(); virtual void v60(void*); };
#endif
struct GR { u8 p[0x12]; s16 x12, x14, x16, x18; u8 p1[4]; s16 x1e, x20; u8 p2[0x2a]; u8 x4c, x4d; u8 p3[2]; union { struct { u8 x50, x51; } b; s16 x50s; }; s16 x52, x54, x56, x58, x5a, x5c, x5e; u8 p4[4]; s16 x64; u8 p5[0xa]; int x70; };
void unitListWindowDrawCursor(GR* o, Ctx* a) {
        int cw;
    int rh;
    int px;
    s16 x;
    s16 y;
    int hl;
    int h;
    ((GV*)o)->v18(a);
    cw = ((GV*)o)->v44();
    {
        int cols = o->x5c;
        int pos = o->x52;
        px = o->x56;
        int top = o->x5a;
        rh = o->x5e;
        int mx = cw * (s16)(pos % cols);
        int my = rh * (s16)((s16)(pos / cols) - top);
        x = mx + o->x1e;
        y = my + o->x20;
    }
    if ((px == -0x8000 && o->x58 == -0x8000) || (fn_8028DB44(px - x) <= 1 && fn_8028DB44(o->x58 - y) <= 1)) {
        o->x56 = x;
        o->x58 = y;
    } else {
        o->x56 = (px + x + 1) >> 1;
        o->x58 = (y + o->x58 + 1) >> 1;
    }
    if (o->b.x50 && o->x70) {
        hl = 0;
        int b = 0;
        if (a->x2d || a->x2e) b = 1;
        if (!b) {
            void* t;
            if (a->x34) t = a->x38->x8; else t = 0;
            if (t == o) hl = 1;
        }
#if TARGET_PC   /* mouse pointing (port/rvl-extra/mouse.cpp): the cell under the mouse */
        if (hl) {
            extern int fe10_mouse_grid(const void* o, int x0, int y0, int cw, int rh, int cols, int top, int n, int vis, const float* m60);
            extern f32* drawStateMatrixGet(f32*);
            extern void gridCursorToCellScrolling(void*, int);
            int vis = o->x5e > 0 ? ((s16)(o->x18 - o->x14) - o->x20) / o->x5e : 0;
            extern void fe10_mouse_grid_defer(const void* o, int t);
            extern int fe10_mouse_grid_stale(const void* o);
            int t1 = fe10_mouse_grid_stale(o);   /* no input step of uiGridCursorMove took it: set it here */
            if (t1 >= 0 && t1 != o->x52) gridCursorToCellScrolling(o, t1);
            int t2 = fe10_mouse_grid(o, o->x1e, o->x20, cw, o->x5e, o->x5c, o->x5a, o->x70, vis, drawStateMatrixGet(0));
            if (t2 >= 0 && t2 != o->x52) fe10_mouse_grid_defer(o, t2);
        }
#endif
        gfxStateBegin();
        gfxDepthAdd(-2.0f);
        gfxStateEnd();
        h = o->x5e;
        h = (h - textLineHeightScaled(1.0f, -1)) >> 1;
        cursorArrowBounceDraw(o->x56, o->x58 + h, hl);
        gfxStateBegin();
        gfxDepthAdd(3.0f);
        gfxStateEnd();
        ((GV*)o)->v58((s16)(x - o->x1e), y, (s16)cw, rh, hl);
    }
    ((GV*)o)->v60(a);
    gfxStateBegin();
    gfxClearStateCallback();
    gfxSetRgbScale(0x80);
    gfxStateEnd();
}
struct GS { u8 p[0x12]; s16 x12, x14, x16, x18; u8 p1[4]; s16 x1e, x20; u8 p2[0x32]; struct { u8 x50, x51; } b; s16 x52, x56_, x56, x58, x5a, x5c, x5e; u8 p4[0x10]; int x70; };
void eduSkillListDrawCursor(GS* o, Ctx* a) {
        int cw;
    int rh;
    int px;
    s16 x;
    s16 y;
    int hl;
    int h;
    ((GV*)o)->v18(a);
    cw = ((GV*)o)->v44();
    {
        int cols = o->x5c;
        int pos = o->x52;
        px = o->x56;
        int top = o->x5a;
        rh = o->x5e;
        int mx = cw * (s16)(pos % cols);
        int my = rh * (s16)((s16)(pos / cols) - top);
        x = mx + o->x1e;
        y = my + o->x20;
    }
    if ((px == -0x8000 && o->x58 == -0x8000) || (fn_8028DB44(px - x) <= 1 && fn_8028DB44(o->x58 - y) <= 1)) {
        o->x56 = x;
        o->x58 = y;
    } else {
        o->x56 = (px + x + 1) >> 1;
        o->x58 = (y + o->x58 + 1) >> 1;
    }
    if (o->b.x50 && o->x70) {
        hl = 0;
        int b = 0;
        if (a->x2d || a->x2e) b = 1;
        if (!b) {
            void* t;
            if (a->x34) t = a->x38->x8; else t = 0;
            if (t == o) hl = 1;
        }
        gfxStateBegin();
        gfxDepthAdd(-2.0f);
        gfxStateEnd();
        h = o->x5e;
        h = (h - textLineHeightScaled(1.0f, -1)) >> 1;
        cursorArrowBounceDraw(o->x56, o->x58 + h, hl);
        gfxStateBegin();
        gfxDepthAdd(3.0f);
        gfxStateEnd();
        ((GV*)o)->v58((s16)(x - o->x1e), y, (s16)cw, rh, hl);
    }
    ((GV*)o)->v60(a);
    gfxStateBegin();
    gfxClearStateCallback();
    gfxSetRgbScale(0x80);
    gfxStateEnd();
}
}
