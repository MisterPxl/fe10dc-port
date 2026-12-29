#include "game/names.h"
/* symcheck: r21 review, flag was an artefact. eduSkillListCursorPoint: (a) stale temporaries in r7-r9 before uiNodeMapPoint
   (reads r3-r5); the stack pair passed is equal. See docs/SCHED_REVIEW.md. */
/* eduSkillListCursorPoint: class `sched` (round 19): same instructions per basic block as the original, a few of them
   (independent loads, constants or stores) in another order; checked with tools/equiv/dd.py. */
#include "game/rI_801DD7D4/types.h"
#pragma auto_inline off
extern "C" {
struct XY { s16 x, y; };
XY* uiNodeMapPoint(void*, XY*, XY*);
#if TARGET_PC
class GW { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } int v38() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); } int v3C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); } int v40() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x40); } int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); } };
#else
class GW { public: virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(); virtual int v38(); virtual int v3C(); virtual int v40(); virtual int v44(); };
#endif
#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct GD { FE10_P32(void) vt; u8 p4[0x1a]; s16 a1e, a20; u8 p22[0x34]; s16 a56; u8 p58[6]; s16 a5e, a60, a62; };
#else
struct GD { void* vt; u8 p4[0x1a]; s16 a1e, a20; u8 p22[0x34]; s16 a56; u8 p58[6]; s16 a5e, a60, a62; };
#endif
static inline XY mk(s16 x, s16 y) { XY p; p.x = x; p.y = y; return p; }
static inline void st(XY& p, s16 x, s16 y) { p.x = x; p.y = y; }
static inline XY cell(GW* g, s16 col, s16 row) { GD* o = (GD*)g; int w = g->v44(); XY p; p.x = w * col + o->a1e; p.y = o->a62 * row + o->a20; return p; }
XY eduSkillListCursorPoint(GW* g) {
    GD* o = (GD*)g;
    int w = g->v44();
    XY out; XY p;
s16 h = o->a62; s16 c = o->a60; s16 y0 = o->a20; s16 b = o->a5e; s16 n = o->a56; s16 x0 = o->a1e; int q = n / c;
    st(p, w * (s16)(n - q * c) + x0, h * (s16)((s16)q - b) + y0);
    return *uiNodeMapPoint(g, &out, &p);
}

}
