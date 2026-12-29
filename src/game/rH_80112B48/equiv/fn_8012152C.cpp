#include "game/names.h"
/* unitFindWarpDestination (0x1D4): `sched` (round 21, tools/check_regs.py; 117 of 117 instructions). symcheck --anon:
 * 22 blocks, 0 differ. Moved lines (dd.py): only in the entry block: `addi r30` of the map address and
 * `mr r20,r3` swap, and the address arithmetic of the "lift the unit" byte (extsb/slwi/add, li 0, li 6, mr r3)
 * is scheduled in another order with the sum as m + idx instead of idx + m. check_func.py's one "wrong
 * reference" (+0x1E) is the artefact of that one-slot shift.
 * Finds the cheapest free tile near (*ox, *oy) for unit `u` (names guessed): with the unit lifted off the map,
 * rebuilds the movement grid from (*ox, *oy) (range 0x40, movement type from the pooled name at
 * lbl_80369010+0x51), then scans the playable area for the reachable tile with the lowest cost that is not
 * marked in g5, not refused by aiTileClosedToArmy2Unit, unoccupied and passable (mapTileMoveCostForUnit <= 30000), and writes it back
 * to *ox, *oy. Self-contained version of wip/r7_fn_8012152C.txt.
 */
#include "game/rH_80112B48/unit.h"
#include "game/rH_80112B48/map.h"
#pragma auto_inline off
#pragma use_lmw_stmw on
extern "C" {
extern Map lbl_803EC898;
extern char lbl_80369010[];
extern void* jobRecordByName(void*);
extern void mapPlaneSelect(Map*, int);
extern void mapMoveCostGridBuildForUnit(Map*, Unit*);
extern s16 mapTileMoveCostForUnit(Map*, int, int);
#if TARGET_PC
extern FE10_PROTO void mapMoveCostArmyFlagsSet(Map*, p32arg);
#else
extern void mapMoveCostArmyFlagsSet(Map*, int);
#endif
extern void mapMoveCostGridBuildForClass(Map*, void*);
extern void mapMoveRangeFloodFill(Map*, int, int, int);
extern int aiTileClosedToArmy2Unit(Unit*, int, int);
void unitFindWarpDestination(Unit* u, s8* ox, s8* oy);
}
static inline void Sc(Map* m, Unit* u, s8* ox, s8* oy) {
    u16 best;
    u8 keep = m->ter[0][u->x + u->y * 0x40];
    int y;
    m->ter[0][u->x + u->y * 0x40] = 0;
    mapPlaneSelect(m, 6);
    mapMoveCostArmyFlagsSet(m, 0);
    mapMoveCostGridBuildForClass(m, jobRecordByName(lbl_80369010 + 0x51));
    mapMoveRangeFloodFill(m, *ox, *oy, 0x40);
    mapMoveCostGridBuildForUnit(m, u);
    best = 9999;
    for (y = m->y0; y <= m->y1 - 1; y++) {
        int x;
        for (x = m->x0; x <= m->x1 - 1; x++) {
            if (((s16*)m->cur)[(s8)x + (s8)y * 0x40] >= 0) {
                Map* q = (Map*)((u8*)m + (s8)y * 0x40 + (s8)x);
                if (*(s8*)q->g5 == 0 && aiTileClosedToArmy2Unit(u, (s8)x, (s8)y) == 0 && q->ter[0][0] == 0) {
                    if (mapTileMoveCostForUnit(m, (s8)x, (s8)y) <= 30000) {
                        s16 c = ((s16*)m->cur)[(s8)x + (s8)y * 0x40];
                        if (best > (u16)c) {
                            *ox = x;
                            best = c;
                            *oy = y;
                        }
                    }
                }
            }
        }
    }
    m->ter[0][u->x + u->y * 0x40] = keep;
}
extern "C" void unitFindWarpDestination(Unit* u, s8* ox, s8* oy) {
    Sc(&lbl_803EC898, u, ox, oy);
}
