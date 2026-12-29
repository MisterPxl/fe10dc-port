#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" void roundHpStepWriteBack(void) {
    if (armyUnitRecordFromIndex(recordListCurrent(&lbl_803E7320))) {
        battleResultsWriteBack(&lbl_803C8E80);
        eventListEnd((u8*)&lbl_803C8E80 + 0xde0);
    }
}
