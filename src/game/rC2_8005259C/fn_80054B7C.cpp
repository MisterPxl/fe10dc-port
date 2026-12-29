#include "game/names.h"
#include "game/rC2_8005259C/more.h"
#pragma use_lmw_stmw on

extern "C" void roundHpStepUnitDefeatCount(void) {
    int t;
    U5* u = (U5*)armyUnitRecordFromIndex(recordListCurrent(&lbl_803E7320));
    if (u) {
        t = 0;
        u8 k = u->f4->b8;
        if (!skillTableHasName(u->x12c, lbl_804CA58C) && !u->b114) {
            t = 1;
        }
        unitHandleZeroHp(u);
        if (t) {
            switch (k) {
            case 0: GD->c8++; GD->hc0++; break;
            case 1: GD->cc++; GD->hc2++; u->h384++; u->h386++; break;
            case 2: GD->d0++; GD->hc4++; break;
            case 3: GD->d4++; GD->hc6++; break;
            }
        }
    }
}
