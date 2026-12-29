#include "game/names.h"
/* symcheck: r21 review, flag was an artefact. mapGroundScrollAdvance: (a) tool bug: `@sda21(r0)` base (fixed in symcheck.py).
   See docs/SCHED_REVIEW.md. */
/* mapGroundScrollAdvance (0x80): functionally equal at `sched` level (tools/check_regs.py, round 20). Scrolls the wrapped
 * map origin by one step (names guessed). From wip/near3.cpp, the already matched neighbours removed.
 * Moved instructions (tools/equiv/dd.py): the three sda byte loads (lbl_804CB84D/E/F) and their `extsb` come in
 * another order; all loads are before the first store, so the order is free.
 */
#include "game/rL_80133EB4/map3d.h"
#pragma auto_inline off
struct Wx { u8 pad[0x31]; u8 x31; };
#if TARGET_PC
struct MA { u8 pad[0x18]; FE10_P32(Wx) x18; };
#else
struct MA { u8 pad[0x18]; Wx* x18; };
#endif
#if TARGET_PC
class VO { public: u8 pad[0x6C]; uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v(Vec* a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08, a0); } };
#else
class VO { public: u8 pad[0x6C]; virtual void v(Vec*); };
#endif
#if TARGET_PC
struct H44 { u8 pad[0x44]; FE10_P32(VO) x44; };
#else
struct H44 { u8 pad[0x44]; VO* x44; };
#endif
struct Grid { s32 w, h; u8 pad[0x20000]; };
struct P14 { u8 pad[8]; f32 x8, xc; };
#if TARGET_PC
struct C5 { u8 pad[0x14]; FE10_P32(P14) x14; };
#else
struct C5 { u8 pad[0x14]; P14* x14; };
#endif
struct Cm { f32 x0, x4, x8, xc, x10; };
extern "C" {
extern u8 lbl_804CB834;
extern void weatherNodeSetKind(Wx*, int);
extern void weatherSparksFromLamps(Wx*);
extern u8 lbl_804CB84C;
extern s8 lbl_804CB84D, lbl_804CB84E, lbl_804CB84F, lbl_804CB850;
extern u8 lbl_804CB852;
extern Grid lbl_803EC898;
static inline void Mv(u8 h, u8 w, s8 dx, s8 y) {
    s8 x = lbl_804CB84D;
    s8 dy = lbl_804CB850;
    lbl_804CB852 = 1;
    int a = x + w - dx;
    int b = y + h - dy;
    lbl_804CB84D = a % w;
    lbl_804CB84E = b % h;
}
void mapGroundScrollAdvance(void) {
    if (lbl_804CB84C) {
        Mv(lbl_803EC898.h, lbl_803EC898.w, lbl_804CB84F, lbl_804CB84E);
    }
}
}
