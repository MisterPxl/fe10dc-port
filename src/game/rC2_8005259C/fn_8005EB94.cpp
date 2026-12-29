#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" int menuSelectItemShop(void* a, Menu* m, MenuEntry* e) {
    if (e->active == 2) {
        HELP_XY();
        procBasePopupHelpSpawn(lbl_8037F56C, m, x, y);
        return 0;
    }
    actionStateSet(&lbl_803CA870, 0x89);
    lbl_804CB550 = 0x89;
    return 5;
}
