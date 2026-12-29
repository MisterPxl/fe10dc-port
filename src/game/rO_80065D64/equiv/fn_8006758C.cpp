#include "game/names.h"
/* Round 20, functionally equal (check_regs.py: sched): unitSlotsRangeMark. Self-contained. fn_80067168.cpp with exported bodies removed plus the fragment from wip/near.cpp. Changed: mx and i are initialised after the terrain byte is cleared (the original uses a separate li r0,0 for that store). Moved (harmless): slwi of y and extsb of x swapped in the index computation. */
/* Move range display for units, 80067168..800677E0. */
#include "game/rO_80065D64/trap.h"
#pragma auto_inline off

extern "C" {
extern void mapPlaneSelect(Map*, int);
extern void mapMoveCostGridBuildForUnit(Map*, Unit*);
extern void mapMoveCostArmyFlagsSet(Map*, u8*);
extern s8 unitEffectiveMovement(Unit*);
extern void mapMoveRangeFloodFill(Map*, s8, s8, u16);
extern void mapPlaneFill(Map*, int, int);
extern void unitBallistaRangeMark(Unit*);
extern void unitSlotsRangeMark(Unit*);
extern void mapRangeMarkFromStoppableSquares(int,int);
extern int mapObjCountGet(TrapList*);
extern void mapRangeFillFrom(Map*, s8, s8, int, int);
extern int unitCanUseWeaponItem(Unit*, u8*);
extern u8 itemMinRangeBase(u8*, Unit*);
extern u8 itemMaxRangeWithSkill(u8*, Unit*);
extern int skillTableHasName(void*, void*);
extern void* lbl_804CA510;
extern u8* itemRecordById(u8);
extern void mapRangeClipToSide(Map*, s8, s8, u8);
void unitMoveRangeComputeWithExtras(Unit* u);

void unitMoveRangeCompute(Unit* u);


#pragma push
#pragma use_lmw_stmw on

void unitPlaceFreeTileScan(Unit* u);

void mapRangeMarkFromStoppableSquares(int a, int b);


static inline int RangeMin(Inv* it, Unit* u) {
    if (it->item != 0) {
        return itemMinRangeBase(it->item, u);
    }
    return 0;
}

static inline int RangeMax(Inv* it, Unit* u) {
    if (it->item != 0) {
        return itemMaxRangeWithSkill(it->item, u);
    }
    return 0;
}

void unitAttackRangeMarkFromTile(Unit* u);

void unitSlotsRangeMark(Unit* u);
void unitBallistaRangeMark(Unit* u);

#pragma pop

void flutterOverlayPrepareNop(void);

}

#pragma use_lmw_stmw on
/* ---- from build/tmp/r20small/rO/frag_fn_8006758C.cpp ---- */
extern "C" {
/* from fn_80067168.cpp: 71 of 77 words differ */
void unitSlotsRangeMark(Unit* u) {
    Map* m = &lbl_803EC898;
    Inv* it = u->inv;
    s8 mn = 100;
    s8 mx;
    int i;
    int idx = u->x + (u->y << 6);
    u8 save = m->ter[0][idx];
    m->ter[0][idx] = 0;
    mx = 0;
    i = 0;
    for (; i < 7; i++) {
        if (it == 0 || it->item == 0) {
            break;
        }
        if (unitCanUseWeaponItem(u, it->item)) {
            int a = RangeMin(it, u);
            int b = RangeMax(it, u);
            if (mn > a || b > mx) {
                if (a < mn) {
                    mn = a;
                }
                if (mx < b) {
                    mx = b;
                }
                mapRangeMarkFromStoppableSquares((s8)a, (s8)b);
            }
        }
        it++;
    }
    lbl_803EC898.ter[0][u->x + (u->y << 6)] = save;
}
}
