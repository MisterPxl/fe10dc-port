#include "game/names.h"
/* EQUIVALENT (register-only, round 19): bondCritBonusSumNearby at regs level; r14 wip with the second loop's increments in original order (e2++, i++). */
/* Support-pair bonus: sum over adjacent active pairs, 80112CD4. */
#include "game/rH_80112B48/unit.h"
#include "game/rH_80112B48/map.h"
#pragma auto_inline off
extern "C" {
#if TARGET_PC
struct PairEnt { FE10_P32(void) a; FE10_P32(void) b; u8 c; s8 d; };
/* host: lbl_804CB7E4 is the KiznaData table used in place in FE10Data (big-endian pointer fields, resolved
   in place by entryListResolveRecords through FE10_BP32); lbl_803EC418 is a runtime array (native slots) */
struct PairEntF { FE10_BP32(void) a; FE10_BP32(void) b; u8 c; s8 d; };
#else
struct PairEnt { void* a; void* b; u8 c; s8 d; };
#define PairEntF PairEnt
#endif
extern PairEntF* lbl_804CB7E4;
extern PairEnt lbl_803EC418[];
extern int lbl_804CB800;
extern u32 lbl_804CB700;
extern Map lbl_803EC898;
extern Unit* unitFindByPersonId(void*);
extern u8 unitTileDistance(Unit*, Unit*);
extern int mapTilesAdjacentOpen(Map*, int, int, int, int);
#define OK(R, m, z, a, b, s) \
    if (a == 0 || b == 0) { R = 0; } \
    else if (unitTileDistance(a, b) != 1) { R = 0; } \
    else { \
    s = m->unk2623D != 0; \
    m->unk2623D = z; \
    if (!mapTilesAdjacentOpen(m, a->x, a->y, b->x, b->y)) { R = 0; } \
    else { \
    m->unk2623D = s; \
    R = a->team == b->team; } }
#pragma push
#pragma use_lmw_stmw on
s8 bondCritBonusSumNearby(Unit* u, int k) {
    /*P*/
    Map* m1;
    int z2;
    int z1;
    Map* m2;
    Unit* a;
    Unit* b2;
    Unit* b;
    Unit* a2;
    PairEntF* e;
    PairEnt* e2;
    int n;
    int i;
    BOOL s;
    BOOL s2;
    /*E*/
    n = 0;
    if (lbl_804CB700 & 0x20000) {
        return 0;
    }
    m1 = &lbl_803EC898;
    z1 = 0;
    for (e = lbl_804CB7E4; e->a; e++) {
        if (e->c == 1 && (u->person == e->a || u->person == e->b) && k == 0) {
            b = unitFindByPersonId(e->b);
            a = unitFindByPersonId(e->a);
            {
            BOOL R;
            OK(R, m1, z1, a, b, s)
            if (R) {
                n += e->d;
            }
            }
        }
    }
    e2 = lbl_803EC418;
    m2 = &lbl_803EC898;
    z2 = 0;
    for (i = 0; i < lbl_804CB800; e2++, i++) {
        if (e2->c == 1 && (u->person == e2->a || u->person == e2->b) && k == 0) {
            b2 = unitFindByPersonId(e2->b);
            a2 = unitFindByPersonId(e2->a);
            {
            BOOL R;
            OK(R, m2, z2, a2, b2, s2)
            if (R) {
                n += e2->d;
            }
            }
        }
    }
    return n;
}
#pragma pop
}
