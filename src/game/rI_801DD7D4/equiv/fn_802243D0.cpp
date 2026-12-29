#include "game/names.h"
/* eduSkillListHighlightDraw: draws the selection cursor of a scrolling grid when the selected cell is visible. */
#include "game/rI_801DD7D4/types.h"
#pragma auto_inline off
extern "C" {
void gfxStateBegin(void);
void gfxStateEnd(void);
void gfxDepthAdd(f32);
void gfxClearStateCallback(void);
void gfxSetRgbScale(int);
int textLineHeightScaled(f32, int);
void cursorArrowBounceDraw(int, int, int);
}
#if TARGET_PC
class Grid { public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18, a0); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } int v38() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); } int v3C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); }
    int v40() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x40); } int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); } int v48() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x48); } int v4C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x4C); } int v50() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x50); } int v54() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x54); } int v58(int a0, int a1, int a2, int a3, int a4) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x58, a0, a1, a2, a3, a4); }
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2];
    f32 sx, sy, sz; u32 flags; FE10_P32(void) parent; u8 p40[0x15]; u8 a55; u8 p56[2]; s16 cur; u8 p5a[4]; s16 top; s16 cols; s16 rowH; u8 p64[4]; s16 scroll;
};
#else
class Grid { public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(void*); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(); virtual int v38(); virtual int v3C();
    virtual int v40(); virtual int v44(); virtual int v48(); virtual int v4C(); virtual int v50(); virtual int v54(); virtual int v58(int, int, int, int, int);
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2];
    f32 sx, sy, sz; u32 flags; void* parent; u8 p40[0x15]; u8 a55; u8 p56[2]; s16 cur; u8 p5a[4]; s16 top; s16 cols; s16 rowH; u8 p64[4]; s16 scroll;
};
#endif
extern "C" void eduSkillListHighlightDraw(Grid* o, void* c) {
    if (o->a55) {
        int colW;
        s16 rowH, col, row, x, y;
        int d, yy, cy;
        o->v18(c);
        gfxStateBegin();
        gfxDepthAdd(-0.5f);
        gfxStateEnd();
        colW = o->v44();
        {
            int q = o->cur / o->cols;
            col = o->cur - q * o->cols;
            row = (s16)q - o->top;
        }
        rowH = o->rowH;
        x = colW * col + o->tx;
        y = rowH * row + o->ty;
        d = (rowH - textLineHeightScaled(1.0f, -1)) >> 1;
        yy = o->scroll + y;
        cy = d + yy;
        if (cy >= o->ty && (s16)(o->iy1 - o->iy0) - o->ty >= rowH + yy - d) {
            gfxStateBegin();
            gfxSetRgbScale(0x40);
            gfxStateEnd();
            cursorArrowBounceDraw(x, cy, 0);
            gfxStateBegin();
            gfxDepthAdd(2.0f);
            gfxStateEnd();
            o->v58((s16)(x - o->tx), (s16)yy, (s16)colW, rowH, 0);
        }
    }
    gfxStateBegin();
    gfxClearStateCallback();
    gfxSetRgbScale(0x80);
    gfxStateEnd();
}
