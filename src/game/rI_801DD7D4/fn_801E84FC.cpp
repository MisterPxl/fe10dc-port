#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
extern "C" {
int textLineHeightScaled(int, f32);
void gfxStateBegin(void);
void gfxStateEnd(void);
void gfxDepthAdd(f32);
void gfxSetRgbScale(int);
void gfxClearStateCallback(void);
void cursorArrowBounceDraw(int, int, int);
}
#if TARGET_PC
struct W { uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); } void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void v3C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); } void v48() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x48); } void v4C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x4C); } void v50() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x50); } void v54() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x54); } void v58(s16 a0, s16 a1, s16 a2, s16 a3, int a4) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x58, a0, a1, a2, a3, a4); }
  u8 p4[0xe]; s16 x12, x14, x16, x18; u8 p1a[4]; s16 x1e, x20; u8 p22[0x2f]; u8 x51; s16 x52, x54; u8 p56[4]; s16 x5a, x5c, x5e; u8 p60[4]; s16 x64; };
#else
struct W { virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3C(); virtual void v40(); virtual int v44(); virtual void v48(); virtual void v4C(); virtual void v50(); virtual void v54(); virtual void v58(s16, s16, s16, s16, int);
  u8 p4[0xe]; s16 x12, x14, x16, x18; u8 p1a[4]; s16 x1e, x20; u8 p22[0x2f]; u8 x51; s16 x52, x54; u8 p56[4]; s16 x5a, x5c, x5e; u8 p60[4]; s16 x64; };
#endif
extern "C" void unitListWindowHighlightDraw(W* o) {
/*P*/
    int w;
    s16 h;
    s16 x;
    int yy;
    int ty;
    s16 y;
/*E*/
    if (o->x51) {
        o->v18();
        gfxStateBegin();
        gfxDepthAdd(-0.5f);
        gfxStateEnd();
        w = o->v44();
        {
        s16 cols = o->x5c;
        s16 cur = o->x54;
        s16 top = o->x5a;
        h = o->x5e;
        { int m = w * (s16)(cur % cols); x = m + o->x1e; }
        { int m2 = h * (s16)((s16)(cur / cols) - top); y = m2 + o->x20; }
        }
        {
        int fh = textLineHeightScaled(-1, 1.0f);
        yy = o->x64 + y;
        s16 d = (h - fh) >> 1;
        ty = d + yy;
        if (ty >= o->x20 && (s16)(o->x18 - o->x14) - o->x20 >= h + yy - d) {
            gfxStateBegin();
            gfxSetRgbScale(0x40);
            gfxStateEnd();
            cursorArrowBounceDraw(x, ty, 0);
            gfxStateBegin();
            gfxDepthAdd(2.0f);
            gfxStateEnd();
            o->v58(x - o->x1e, yy, w, h, 0);
        }
        }
    }
    gfxStateBegin();
    gfxClearStateCallback();
    gfxSetRgbScale(0x80);
    gfxStateEnd();
}
