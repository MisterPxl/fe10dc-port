#include "game/names.h"
/* EXACT (round 23a): baseCharGridCursorPoint, from equiv/fn_8022A7CC.cpp; const GD* parameter moves the first field load into the prologue */
/* (older header, kept for history)  baseCharGridCursorPoint: class `sched` (round 19): same instructions per basic block as the original, a few of them
   (independent loads, constants or stores) in another order; checked with tools/equiv/dd.py. */
#include "game/rI_801DD7D4/types.h"
#pragma auto_inline off
extern "C" {
struct XY { s16 x, y; };
XY* uiNodeMapPoint(void*, XY*, XY*);
#if TARGET_PC
class GW { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } int v38() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); } };
#else
class GW { public: virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(); virtual int v38(); };
#endif
#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct GD { FE10_P32(void) vt; u8 p4[0x48]; s16 a4c, a4e; };
#else
struct GD { void* vt; u8 p4[0x48]; s16 a4c, a4e; };
#endif
XY baseCharGridCursorPoint(const GD* o) {
    s16 x = o->a4c;
    GW* g = (GW*)o;
    s16 y = o->a4e - g->v38();
    int w = g->v30();
    int h = g->v34();
    XY out; XY p;
    p.x = x * w; p.y = y * h;
    return *uiNodeMapPoint(g, &out, &p);
}

}
