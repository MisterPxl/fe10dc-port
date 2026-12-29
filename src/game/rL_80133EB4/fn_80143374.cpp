#include "game/names.h"
/* Scroll offset for the map view. */
#include "game/rL_80133EB4/types.h"
struct P14 { u8 pad[8]; f32 x8, xc; };
#if TARGET_PC
struct C5 { u8 pad[0x14]; FE10_P32(P14) x14; };
#else
struct C5 { u8 pad[0x14]; P14* x14; };
#endif
extern "C" {
extern f32 lbl_804CB854, lbl_804CB858;
void mapGroundScrollTexOffsetSet(void* a, void* b, C5* c) {
    f32 k = lbl_804CB854;
    f32 n = lbl_804CB858;
    P14* p = c->x14;
    f32 m = -n;
    p->x8 = k;
    p->xc = m;
}
}
