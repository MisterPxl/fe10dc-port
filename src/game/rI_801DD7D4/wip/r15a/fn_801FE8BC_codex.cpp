#include "game/names.h"
/* Round 15 continuation: 9/31 words differ; scalar loads made explicit. */
#include "game/rI_801DD7D4/types.h"
struct Pt { s16 x, y; };
extern "C" Pt* uiNodeMapPoint(void*, Pt*, Pt*);
#if TARGET_PC
struct W { uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } u8 p[0x1a]; s16 x1e, x20; u8 p22[0x36]; s16 a[12]; s16 b[12]; };
#else
struct W { virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual int v34(); u8 p[0x1a]; s16 x1e, x20; u8 p22[0x36]; s16 a[12]; s16 b[12]; };
#endif
struct PC { s16 x, y; PC(s16 a, s16 b) { x = a; y = b; } };
struct PI { s16 x, y; PI(int a, int b) { x = a; y = b; } };
static inline Pt* pp(W* o, Pt* out, const PC& p) { return uiNodeMapPoint(o, out, (Pt*)&p); }
static inline Pt* pp(W* o, Pt* out, const PI& p) { return uiNodeMapPoint(o, out, (Pt*)&p); }
extern "C" Pt uiListCursorRowAnchor(W* o) {
    int x;
    int y;
    int b;
    int a;
    int i = o->v34();
    Pt out;
x = o->x1e;
y = o->x20;
a = o->a[i];
b = o->b[i];
    PC p(x, (s16)(b - a) * 0x1c + y);
    return *uiNodeMapPoint(o, &out, (Pt*)&p);
}
