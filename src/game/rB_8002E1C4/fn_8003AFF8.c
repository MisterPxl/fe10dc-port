#include "game/names.h"
#include "game/rB_8002E1C4/types.h"

/* Map-range highlight helpers. Each builds a small functor on the stack
 * ({vtable, unit}) and runs it over the map around the unit's position. */

typedef struct MapUnit {
    u8 pad[0x102];
    s8 x;     /* 0x102 */
    s8 y;     /* 0x103 */
    u8 pad104[0x114 - 0x104];
    s8 x114;    /* current HP */
} MapUnit;

typedef struct Functor {
    void* vt;
    MapUnit* u;
} Functor;

extern u8 lbl_803E7320[];
void pairListInit(void* map);            /* clear highlight layer */
void neighbourUnitsOpenVisit(Functor* f, s8 x, s8 y); /* run functor over range */

#define RANGE_FN(name, vtbl) \
    extern u8 vtbl[]; \
    void name(MapUnit* u) \
    { \
        Functor f; \
        f.vt = vtbl; \
        f.u = u; \
        pairListInit(lbl_803E7320); \
        neighbourUnitsOpenVisit(&f, f.u->x, f.u->y); \
    }

RANGE_FN(adjacentScanFriendlyTarget, lbl_803795C8)
RANGE_FN(adjacentScanItemSlots, lbl_803795B8)
RANGE_FN(adjacentScanHostileNonBoss, lbl_803795A8)
RANGE_FN(adjacentDispatchOwnTeamFlagged, lbl_80379598)
RANGE_FN(adjacentDispatchFriendly, lbl_80379588)
RANGE_FN(adjacentScanHostileNonBossAlt, lbl_80379578)
RANGE_FN(valiantTargetsScan, lbl_80379568)
RANGE_FN(adjacentScanFriendlyHurtOrStatus, lbl_80379558)
