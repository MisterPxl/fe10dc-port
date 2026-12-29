#include "game/names.h"
/* EXACT (round 23a): scrollListCursorPoint, tabScrollListCursorPoint, pageScrollListCursorPoint, uiListCursorRowAnchor, from equiv/fn_801ECF94.cpp. Steering: const LV* parameter (load order), ty/cu/tp locals assigned ty, tp, cu (registers), the row offset in an int local and in.y stored before in.x (operand order of the add). */
/* (older header, kept for history)  symcheck: r21 review, flag was an artefact. uiListCursorRowAnchor, pageScrollListCursorPoint, tabScrollListCursorPoint, scrollListCursorPoint: (a) stale
   temporaries before uiNodeMapPoint (reads r3-r5); the stack pair passed is equal. See docs/SCHED_REVIEW.md. */
/* scrollListCursorPoint: class `sched` (round 19): same instructions per basic block as the original, a few of them
   (independent loads, constants or stores) in another order; checked with tools/equiv/dd.py. */
/* scrollListCursorPoint: screen position of the selected row of the active list column
   (x = text origin, y = (cur - top) * 0x1c + text origin y, mapped through uiNodeMapPoint). */
#include "game/rI_801DD7D4/types.h"
#pragma auto_inline off
struct P2 { s16 x, y; };
extern "C" u32* uiNodeMapPoint(void*, P2*, P2*);
#if TARGET_PC
class LV { public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); }
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 p22[0x36]; s16 top[8]; s16 cur[8];
};
#else
class LV { public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34();
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 p22[0x36]; s16 top[8]; s16 cur[8];
};
#endif
#define F16(p, off) (*(s16*)((u8*)(p) + (off)))
static inline void setP(P2* p, s16 x, s16 y) { p->x = x; p->y = y; }
#define POS(fn, CU) \
extern "C" u32 fn(const LV* oc) { \
    LV* o = (LV*)oc; \
    P2 out; \
    P2 in; \
    u8* c = (u8*)o + o->v34() * 2; \
    { s16 ty, cu, tp; ty = o->ty; tp = F16(c, 0x58); cu = F16(c, CU); \
      int d = (s16)(cu - tp) * 0x1c; in.y = d + ty; in.x = o->tx; } \
    return *uiNodeMapPoint(o, &out, &in); \
}
POS(scrollListCursorPoint, 0x68)
POS(tabScrollListCursorPoint, 0x5e)
POS(pageScrollListCursorPoint, 0x64)
POS(uiListCursorRowAnchor, 0x70)
