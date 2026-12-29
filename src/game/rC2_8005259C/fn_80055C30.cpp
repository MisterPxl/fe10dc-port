#include "game/names.h"
#include "game/rC2_8005259C/more.h"
#pragma use_lmw_stmw on

extern "C" void roundHpStepFinish(void) {
    U5* a;
    U5* b;
    Word* w = recordListCurrent(&lbl_803E7320);
    a = (U5*)lbl_803CA870.unit;
    b = (U5*)armyUnitRecordFromIndex(w);
    battleResultsWriteBack(&lbl_803C8E80);
    if (!b->b114) {
        addStat(b->f4->b8, a);
    }
}
