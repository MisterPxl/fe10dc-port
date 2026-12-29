#include "game/names.h"
#include "game/rB_8002E1C4/statefn_bss.h"

void reachScanForAfflicted(MapUnit* u, void* t);
void adjacentScanFriendlyTarget(MapUnit* u);
void reachScanHostileNotRelated(MapUnit* u, void* t);
void stealTargetsScan(MapUnit* u);
void doorOrChestTargetsScan(MapUnit* u, u8* p);
void chestTargetsScan(MapUnit* u);
void doorTargetsScan(MapUnit* u);

MID_FN(actionEnterStatusStaff, INIT_CG, lbl_804CB21A, sState_8003CFD4, lbl_80379BCC, reachScanForAfflicted(lbl_803CA870.unit, TARGET))
MID_FN(actionEnterAdjacentFriendlyArrow, INIT_CG, lbl_804CB21B, sState_8003D09C, lbl_80379B98, adjacentScanFriendlyTarget(lbl_803CA870.unit))
STATE_FN(actionEnterHostileUnrelatedInReach, INIT_CG, lbl_804CB21C, lbl_804CB220, lbl_80379B64, reachScanHostileNotRelated(lbl_803CA870.unit, TARGET))
STATE_FN(actionEnterStealTargets, INIT_CG, lbl_804CB228, lbl_804CB230, lbl_80379B30, stealTargetsScan(lbl_803CA870.unit))
STATE_FN(actionEnterDoorOrChestTargets, INIT_CG, lbl_804CB238, lbl_804CB240, lbl_80379AFC,
         u8 b = lbl_803CA870.x17; doorOrChestTargetsScan(lbl_803CA870.unit, &b))
STATE_FN(actionEnterChestTargets, INIT_CG, lbl_804CB248, lbl_804CB250, lbl_80379AFC, chestTargetsScan(lbl_803CA870.unit))
STATE_FN(actionEnterDoorTargets, INIT_CG, lbl_804CB258, lbl_804CB260, lbl_80379AFC, doorTargetsScan(lbl_803CA870.unit))
