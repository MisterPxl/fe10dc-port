#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" void roundHpStepBattleInit(void* p) {
    battleInitFromTableWithUnit(&lbl_803C8E80, armyUnitRecordFromIndex(recordListCurrent(&lbl_803E7320)), -1);
    battleActionPrepare(&lbl_803C8E80);
    eventListEnd((u8*)&lbl_803C8E80 + 0xde0);
    stateRecoverEffect(p, equipStaffStatusCureApply);
}
