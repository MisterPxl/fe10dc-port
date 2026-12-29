#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" int menuSelectSave(void* a, Menu* m, MenuEntry* e) {
    if (e->active == 2) {
        HELP_XY();
        if (!(lbl_804CB700 & 0x10) && !saveSystemHeaderIsValid(saveSystemBlockAddress())) {
            procBasePopupHelpSpawn(lbl_8037F744, m, x, y);
        }
        return 0;
    }
    actionStateSet(&lbl_803CA870, 0x99);
    lbl_804CB550 = 0x99;
    return 5;
}
