#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" void listUnitTransformStart(int a) {
    muTransformSpawn(armyUnitRecordFromIndex(recordListCurrent(&lbl_803E7320)), a);
}

extern "C" void listUnitSwapToAlternateClass(void) {
    unitSwapToAlternateClass(armyUnitRecordFromIndex(recordListCurrent(&lbl_803E7320)));
}
