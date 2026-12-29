#include "game/names.h"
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

void unitMoveRangeComputeWithExtras(Unit* u) {
    mapPlaneSelect(&lbl_803EC898, 6);
    mapMoveCostGridBuildForUnit(&lbl_803EC898, u);
    mapMoveCostArmyFlagsSet(&lbl_803EC898, u->team);
    s8 y = u->y;
    s8 x = u->x;
    mapMoveRangeFloodFill(&lbl_803EC898, x, y, (s8)unitEffectiveMovement(u));
    mapPlaneSelect(&lbl_803EC898, 7);
    mapPlaneFill(&lbl_803EC898, 9, 0);
    unitBallistaRangeMark(u);
    unitSlotsRangeMark(u);
    mapPlaneSelect(&lbl_803EC898, 6);
}

void unitMoveRangeCompute(Unit* u) {
    mapPlaneSelect(&lbl_803EC898, 6);
    mapMoveCostGridBuildForUnit(&lbl_803EC898, u);
    mapMoveCostArmyFlagsSet(&lbl_803EC898, u->team);
    s8 y = u->y;
    s8 x = u->x;
    mapMoveRangeFloodFill(&lbl_803EC898, x, y, (s8)unitEffectiveMovement(u));
}

#pragma push
#pragma use_lmw_stmw on
void unitPlaceFreeTileScan(Unit* u) {
    int i;
    for (i = 0; i < mapObjCountGet(&lbl_803CB770); i++) {
        Trap* t = At(&lbl_803CB770, i);
        if (t->type == 0xC) {
            t->type = 0x20;
        }
    }
    mapMoveCostGridBuildForUnit(&lbl_803EC898, u);
    mapMoveCostArmyFlagsSet(&lbl_803EC898, 0);
    mapMoveRangeFloodFill(&lbl_803EC898, u->x, u->y, 1000);
    for (i = 0; i < mapObjCountGet(&lbl_803CB770); i++) {
        Trap* t = At(&lbl_803CB770, i);
        if (t->type == 0x20) {
            t->type = 0xC;
        }
    }
}

void mapRangeMarkFromStoppableSquares(int a, int b) {
    s8 y;
    for (y = 0; y < lbl_803EC898.h; y++) {
        s8 x;
        for (x = 0; x < lbl_803EC898.w; x++) {
            if (lbl_803EC898.cost[x + (y << 6)] >= 0 && lbl_803EC898.g5[x + (y << 6)] == 0 &&
                lbl_803EC898.ter[0][x + (y << 6)] == 0) {
                mapRangeFillFrom(&lbl_803EC898, x, y, (u8)a, (u8)b);
            }
        }
    }
}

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

void unitBallistaRangeMark(Unit* u) {
    if (skillTableHasName(u->skills, lbl_804CA510)) {
        int i;
        for (i = 0; i < mapObjCountGet(&lbl_803CB770); i++) {
            Trap* t = At(&lbl_803CB770, i);
            if (t->type == 7 && (s16)lbl_803EC898.cost[t->x + (t->y << 6)] >= 0 && t->d[1] != 0) {
                s8 y;
                s8 x;
                u8* item;
                u8 mx;
                u8 mn;
                item = itemRecordById(t->d[0]);
                y = t->y;
                x = t->x;
                mx = itemMaxRangeWithSkill(item, u);
                mn = itemMinRangeBase(item, u);
                mapRangeFillFrom(&lbl_803EC898, x, y, mn, mx);
                mapRangeClipToSide(&lbl_803EC898, t->x, t->y, t->ext);
            }
        }
    }
}
#pragma pop

void flutterOverlayPrepareNop(void) {}
}
