#include "game/names.h"
/* gridCursorFrameDraw (round m4, m4-b): exact. From wip/r13b/fn_8022ADF0.cpp: the cursor box corners (x, y, x+0x30, y+0x30)
 * are s16 locals computed before the colour, and the box inline takes all four. Eases the cursor position
 * (a50/a52) toward the selected cell and draws an 8-line frame when the parent is in mode 1. */
#include "game/rI_801DD7D4/types.h"
#pragma auto_inline off
extern "C" {
struct C4 { u8 r, g, b, a; };
void gfxStateBegin(void);
void gfxStateEnd(void);
void gfxDepthAdd(f32);
int fn_8028DB44(int);
void panelBorderCornersDraw(s16, s16, s16, s16, u32, const C4&);
struct P3 { u8 p[0x70]; int a70; };
#if TARGET_PC
class MV { public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); } int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } int v38() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); }
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2]; f32 sx, sy, sz; u32 flags; FE10_P32(P3) a3c; u8 p40[0xc]; s16 a4c, a4e, a50, a52;
};
#else
class MV { public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C(); virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(); virtual int v38();
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2]; f32 sx, sy, sz; u32 flags; P3* a3c; u8 p40[0xc]; s16 a4c, a4e, a50, a52;
};
#endif
static inline void box(MV* o, s16 x, s16 y, s16 x2, s16 y2, const C4& k2) {
    panelBorderCornersDraw(x, y - 1, x2, y - 1, o->flags, k2);
    panelBorderCornersDraw(x, y2, x2, y2, o->flags, k2);
    panelBorderCornersDraw(x - 1, y, x - 1, y2, o->flags, k2);
    panelBorderCornersDraw(x2, y, x2, y2, o->flags, k2);
    panelBorderCornersDraw(x, y, x2, y, o->flags, k2);
    panelBorderCornersDraw(x, y2 - 1, x2, y2 - 1, o->flags, k2);
    panelBorderCornersDraw(x, y, x, y2, o->flags, k2);
    panelBorderCornersDraw(x2 - 1, y, x2 - 1, y2, o->flags, k2);
}
void gridCursorFrameDraw(MV* o) {
    int r;
    int cw;
    s16 tx;
    s16 ty;
    int ch;
    int on;
    int cx;
    s16 cy;
    int k;
    s16 xd;
    s16 yd;
    o->v18();
    cx = o->a4c;
    cy = (s16)(o->a4e - o->v38());
    cw = o->v30();
    ch = o->v34();
    tx = cx * cw;
    ty = cy * ch;
    r = o->a50;
    if ((r == -0x8000 && o->a52 == -0x8000) || (fn_8028DB44(r - tx) <= 1 && fn_8028DB44(o->a52 - ty) <= 1)) {
        o->a50 = tx;
        o->a52 = ty;
    } else {
        o->a50 = (r + tx) >> 1;
        o->a52 = (o->a52 + ty) >> 1;
    }
    xd = o->a50;
    yd = o->a52;
    on = o->a3c->a70 == 1;
    if (on) {
        gfxStateBegin();
        gfxDepthAdd(-2.0f);
        gfxStateEnd();
        {
            s16 bx = xd + (((s16)cw - 0x30) >> 1);
            s16 by = yd + (((s16)ch - 0x30) >> 1);
            s16 x2 = bx + 0x30;
            s16 y2 = by + 0x30;
            C4 k2;
            k2.r = 0x9c;
            k2.g = 0x2f;
            k2.b = 0x12;
            k2.a = on ? 0xff : 0x80;
            box(o, bx, by, x2, y2, k2);
        }
    }
}
}
