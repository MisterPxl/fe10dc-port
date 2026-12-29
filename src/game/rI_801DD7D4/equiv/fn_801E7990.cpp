#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
struct Pt { s16 x, y; };
extern "C" Pt* uiNodeMapPoint(void*, Pt*, Pt*);
#if TARGET_PC
struct W { uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); } void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void v3C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); }
  u8 p4[0x1a]; s16 x1e, x20; u8 p22[0x30]; s16 x52; u8 p54[6]; s16 x5a, x5c, x5e; };
#else
struct W { virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3C(); virtual void v40(); virtual int v44();
  u8 p4[0x1a]; s16 x1e, x20; u8 p22[0x30]; s16 x52; u8 p54[6]; s16 x5a, x5c, x5e; };
#endif
extern "C" Pt gridSelectedCellPos(W* o) {
    Pt out;
    Pt p;
/*P*/
    s16 cols;
    s16 cur;
    s16 top;
    s16 h;
    int q;
    int w;
    s16 x;
    s16 y;
/*E*/
    w = o->v44();
    {
    cols = o->x5c;
    cur = o->x52;
    top = o->x5a;
    h = o->x5e;
    { int m = w * (s16)(cur % cols); x = m + o->x1e; }
    q = cur / cols;
    { int m2 = h * (s16)((s16)q - top); y = m2 + o->x20; }
    }
    p.x = x;
    p.y = y;
    return *uiNodeMapPoint(o, &out, &p);
}
