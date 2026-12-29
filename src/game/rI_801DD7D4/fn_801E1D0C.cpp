#include "game/names.h"
/* symcheck: r21 review. REAL BUG FIXED: the draft set x88 = (x44 > x40 - x42); the original computes
   x88 = (x44 < x40 - x42) (the `and` of the branch-free compare takes the other operand, which `sched` accepted as a
   moved instruction). With the fix check_regs.py reports this file `exact` (0 words), symcheck clean. */
/* uiScrollStripDraw: class `sched` (round 19): same instructions per basic block as the original, a few of them
   (independent loads, constants or stores) in another order; checked with tools/equiv/dd.py. */
#include "game/rI_801DD7D4/types.h"
struct C4 { u8 r, g, b, a; };
extern "C" {
void gfxStateBegin(void);
void gfxStateEnd(void);
#if TARGET_PC
FE10_PROTO void gfxStateLoadTexture(p32arg, int);
#else
void gfxStateLoadTexture(int, int);
#endif
void scrollBarDraw(int, int, s16, s16, s16, s16, C4*, u32);
extern s8 lbl_804CBE20;
extern C4 lbl_804CBE28[2];
}
#if TARGET_PC
class Sub { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C(u32 a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C, a0); } };
#else
class Sub { public: virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(u32); };
#endif
#if TARGET_PC
class SB { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18(void* a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18, a0); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); }
  u8 p4[0xe]; s16 x12, x14, x16, x18; u8 p1a[0x1e]; u32 x38; u8 p3c[4]; s16 x40, x42, x44; u8 x46; u8 p47[9]; int x50; Sub s54; u8 p58[8]; u8 x60; u8 p61[0x1b]; Sub s7c; u8 p80[8]; u8 x88; };
#else
class SB { public: virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(void*); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual int v30();
  u8 p4[0xe]; s16 x12, x14, x16, x18; u8 p1a[0x1e]; u32 x38; u8 p3c[4]; s16 x40, x42, x44; u8 x46; u8 p47[9]; int x50; Sub s54; u8 p58[8]; u8 x60; u8 p61[0x1b]; Sub s7c; u8 p80[8]; u8 x88; };
#endif
static inline BOOL gt0(int a) { return a > 0; }
static inline BOOL lt(int a, int b) { return a < b; }
static inline BOOL gt(int a, int b) { return a > b; }
static inline void en(void* p, BOOL v) { *(u8*)p = v; }
static inline void en2(SB* o, int l, int d) { o->x60 = l > 0; o->x88 = d < l; }
static inline void en3(SB* o, int d, int l) { o->x60 = l > 0; o->x88 = d < l; }
extern "C" void uiScrollStripDraw(SB* o, void* a) {
    if (!o->x46) return;
    if (o->x40 <= o->x42) return;
    o->v18(a);
    gfxStateBegin();
    gfxStateLoadTexture(0, (u16)(o->x38 | 0x10));
    gfxStateEnd();
    {
    s16 tot = o->x40;
    f32 k = (f32)(s16)o->v30() / (f32)tot;
    int len = k * o->x44;
    int pos = k * o->x42;
    if (!lbl_804CBE20) {
        lbl_804CBE28[0].r = 0x80; lbl_804CBE28[0].g = 0x80; lbl_804CBE28[0].b = 0xff; lbl_804CBE28[0].a = 0xff;
        lbl_804CBE28[1].r = 0x80; lbl_804CBE28[1].g = 0xff; lbl_804CBE28[1].b = 0x80; lbl_804CBE28[1].a = 0xff;
        lbl_804CBE20 = 1;
    }
    scrollBarDraw(0, 0, o->x16 - o->x12, o->x18 - o->x14, len, pos, &lbl_804CBE28[o->x50], o->x38 | 0x10);
    }
    o->x60 = o->x44 > 0;
    o->x88 = o->x44 < o->x40 - o->x42;
    o->s54.v2C(o->x38);
    o->s7c.v2C(o->x38);
}
