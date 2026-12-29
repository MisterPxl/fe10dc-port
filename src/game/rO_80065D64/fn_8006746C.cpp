#include "game/names.h"
/* Round 23 (r23b), exact: unitAttackRangeMarkFromTile. From equiv/fn_8006746C.cpp; only change: mapRangeFillFrom declared with its
 * CATALOG prototype (Map*, s8, s8, u8, u16) instead of (Map*, s8, s8, int, int). */
/* Round 18, functionally equal (check_regs.py: renamed/regs): unitAttackRangeMarkFromTile. Self-contained: fn_80067168.cpp with its exported fn_ bodies removed (originals the function inlines kept as static inline *_inl copies) plus the function. From wip/near.cpp. */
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
extern void mapRangeFillFrom(Map*, s8, s8, u8, u16);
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
extern "C" {
/* from fn_80067168.cpp: 11 of 72 words differ */
void unitAttackRangeMarkFromTile(Unit* u) {
    int a;
    /*PERM*/
    Inv* it;
    s8 mn;
    s8 mx;
    int i;
    /*ENDPERM*/
    mapPlaneFill(&lbl_803EC898, 6, -1);
    mapPlaneFill(&lbl_803EC898, 9, 0);
    mapPlaneSelect(&lbl_803EC898, 7);
    it = u->inv;
    mn = 100;
    mx = 0;
    for (i = 0; i < 7; i++) {
        if (it == 0 || it->item == 0) {
            break;
        }
        if (unitCanUseWeaponItem(u, it->item)) {
            int b;
            a = RangeMin(it, u);
            b = RangeMax(it, u);
            if (mn > a || b > mx) {
                if (a < mn) {
                    mn = a;
                }
                if (mx < b) {
                    mx = b;
                }
                mapRangeFillFrom(&lbl_803EC898, u->x, u->y, a, b);
            }
        }
        it++;
    }
}


}
