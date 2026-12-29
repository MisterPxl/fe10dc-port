#include "game/names.h"
/* NEAR MISS: 4 of 80 words (recordListNearestEntryLeft is the mirror image). Only the two y loads swap registers
 * (want p->y in r4 and t->y in r5). recordListNearestEntryDown and recordListNearestEntryUp, the same search on the other axis, match. */
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on
#if TARGET_PC
typedef struct Tile { s8 x; s8 y; u8 pad2[0x12]; FE10_P32(struct Tile) n14; FE10_P32(struct Tile) n18; FE10_P32(struct Tile) n1c; FE10_P32(struct Tile) n20; FE10_P32(struct Tile) n24; } Tile;
#else
typedef struct Tile { s8 x; s8 y; u8 pad2[0x12]; struct Tile* n14; struct Tile* n18; struct Tile* n1c; struct Tile* n20; struct Tile* n24; } Tile;
#endif
extern "C" Tile* recordListAt(Word* w, int i);
static inline int iabs(int v) { return v < 0 ? -v : v; }
extern "C" int recordListNearestEntryRight(Tile* t) {
        s16 best;
    Tile* b;
    int i;
    s8 oy;
    Tile* p;
    s8 ty;
    int a2;
    int a;
    s16 d;

    best = 0x7fff;
    b = 0;
    for (i = 0; i < lbl_803E7320.i0; i++) {
        p = recordListAt(&lbl_803E7320, i);
        if (t == p) continue;
        if (t->x >= p->x) continue;
        oy = p->y;
        ty = t->y;
        a2 = ty - oy;
        a = t->x - p->x;

        a2 = iabs(a2); a = iabs(a); d = a + a2;
        if (best < d) continue;
        if (b == 0 || best != d || (b->x == p->x ? b->y < oy : p->x < b->x)) {
            best = d;
            b = p;
        }
    }
    t->n18 = b ? b : t;
    return b != 0;
}
