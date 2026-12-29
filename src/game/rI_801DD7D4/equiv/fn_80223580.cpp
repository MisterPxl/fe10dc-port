#include "game/names.h"
/* eduUnitListMoveCursor (round 19, `renamed`): the old cursor is read once into an s16 and copied into two ints,
   which keeps the original's `extsh` of the lha value before the final compare. */
/* eduUnitListMoveCursor: up/down selection in a short list whose length comes from skillTableCountRestricted (wraps on a fresh press). */
#include "game/rI_801DD7D4/types.h"
#pragma auto_inline off
extern "C" {
void soundSfxStart(const char*, f32);
int skillTableCountRestricted(void*);
extern char lbl_80371DCC[];
}
#if TARGET_PC
class Pad { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); } void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } int v3C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); } int v48() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x48); } };
#else
class Pad { public: virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34(); virtual void v38(); virtual int v3C(); virtual void v40(); virtual void v44(); virtual int v48(); };
#endif
extern "C" Pad* lbl_804CB5B8;
#if TARGET_PC
struct Lst { u8 p[0x50]; s16 cur; u8 p52[0xa]; FE10_P32(u8) x5c; };
#else
struct Lst { u8 p[0x50]; s16 cur; u8 p52[0xa]; u8* x5c; };
#endif
static inline int gcur(Lst* o) { return o->cur; }
#if TARGET_PC
extern "C" int fe10_mouse_grid_take(const void* o);
#endif
extern "C" void eduUnitListMoveCursor(Lst* o) {
#if TARGET_PC   /* mouse pointing: the row the draw eduUnitListDrawCursor found under the mouse */
    { int t = fe10_mouse_grid_take(o); if (t >= 0 && o->cur >= 0 && t != o->cur) { o->cur = t; soundSfxStart(lbl_80371DCC, 0.0f); } }
#endif
    if (!inputBlocked()) {
        int held = lbl_804CB5B8->v3C();
        int trig = lbl_804CB5B8->v48();
        s16 nw0 = o->cur;
        int nw = nw0;
        int cur = nw0;
        u8 n = skillTableCountRestricted(o->x5c + 0x12c);
        s16 m = n;
        if (cur < 0 || m == 0) return;
        if (held & 0x800008) {
            nw = cur - 1;
            if ((s16)nw < 0) {
                if (trig & 0x800008) nw = (s16)(n - 1); else nw = cur;
            }
        } else if (held & 0x400004) {
            nw = cur + 1;
            if ((s16)nw > m - 1) {
                nw = (trig & 0x400004) ? 0 : cur;
            }
        }
        if ((s16)cur != (s16)nw) {
            o->cur = nw;
            soundSfxStart(lbl_80371DCC, 0.0f);
        }
    }
}
