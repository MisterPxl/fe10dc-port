#include "game/names.h"
#include "game/rB_8002E1C4/statefn_bss.h"

void adjacentDispatchOwnTeamFlagged(MapUnit* u);
void adjacentDispatchFriendly(MapUnit* u);
void adjacentScanHostileNonBossAlt(MapUnit* u);
void valiantTargetsScan(MapUnit* u);
void adjacentScanFriendlyHurtOrStatus(MapUnit* u);

STATE_FN(actionEnterSingTargets, INIT_CG, lbl_804CB278, lbl_804CB280, lbl_80379A94, adjacentDispatchOwnTeamFlagged(lbl_803CA870.unit))
STATE_FN(actionEnterAdjacentOwnTeamFlaggedAlt, INIT_CG, lbl_804CB288, lbl_804CB290, lbl_80379A60, adjacentDispatchOwnTeamFlagged(lbl_803CA870.unit))
MID_FN(actionEnterBlissTargets, INIT_CG, lbl_804CB298, sState_8003D79C, lbl_80379A2C, adjacentDispatchFriendly(lbl_803CA870.unit))
MID_FN(actionEnterAdjacentFriendlyArrowSpawnAlt, INIT_GC, lbl_804CB299, sState_8003D854, lbl_803799F8, adjacentDispatchFriendly(lbl_803CA870.unit))
MID_FN(actionEnterSorrowTargets, INIT_CG, lbl_804CB29A, sState_8003D90C, lbl_803799C4, adjacentScanHostileNonBossAlt(lbl_803CA870.unit))
MID_FN(actionEnterHostileTwoFlagArrowAlt, INIT_GC, lbl_804CB29B, sState_8003D9C4, lbl_80379990, adjacentScanHostileNonBossAlt(lbl_803CA870.unit))
MID_FN(actionEnterValiantTargets, INIT_CG, lbl_804CB29C, sState_8003DA7C, lbl_8037995C, valiantTargetsScan(lbl_803CA870.unit))
MID_FN(actionEnterValiantTargetsAlt, INIT_GC, lbl_804CB29D, sState_8003DB34, lbl_80379928, valiantTargetsScan(lbl_803CA870.unit))
BIG_FN(actionEnterFullRecoverTargets, INIT_CG, lbl_804CB29E, sState_8003DBEC, lbl_803798F4, adjacentScanFriendlyHurtOrStatus(lbl_803CA870.unit), sState_8003DBEC.x8 = 0x78)
BIG_FN(actionEnterAdjacentHurtOrStatusSelect, INIT_GC, lbl_804CB29F, sState_8003DCAC, lbl_803798C0, adjacentScanFriendlyHurtOrStatus(lbl_803CA870.unit), sState_8003DCAC.x8 = 0x78)
