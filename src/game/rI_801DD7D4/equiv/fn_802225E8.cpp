#include "game/names.h"
/* eduSkillNearestLiveSlot: class `sched` (round 19): same instructions per basic block as the original, a few of them
   (independent loads, constants or stores) in another order; checked with tools/equiv/dd.py. */
#include "game/rI_801DD7D4/types.h"
#pragma auto_inline off
extern "C" {
struct It { u8 p[0x1f]; u8 a1f; };
#if TARGET_PC
struct Sl { FE10_P32(It) it; u32 b; };
#else
struct Sl { It* it; u32 b; };
#endif
struct Inv { u8 p[0x12c]; Sl s[18]; };
#if TARGET_PC
struct Wy { u8 p[0x50]; s16 a50; u8 p52[0xa]; FE10_P32(Inv) a5c; };
#else
struct Wy { u8 p[0x50]; s16 a50; u8 p52[0xa]; Inv* a5c; };
#endif
static inline Sl* nth(Wy* o, int n) {
    Sl* s;
    for (int i = 0; i < 18; i++) {
        s = &o->a5c->s[i];
        if (s != NULL && s->it != NULL && s->it->a1f != 0) {
            if (n-- == 0) return s;
        }
    }
    return NULL;
}
s16 eduSkillNearestLiveSlot(Wy* o, s16 n) {
    if (nth(o, n) != NULL) return n;
    if (n > 5) n = 5;
    if (n < 0) n = 0;
    n--;
    while ((s16)n >= 0 && nth(o, (s16)n) == NULL) n--;
    return nth(o, (s16)n) != NULL ? n : -1;
}
Sl* eduUnitListSelectedSlot(Wy* o);

}