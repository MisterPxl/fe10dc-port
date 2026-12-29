#include "game/names.h"
#include "game/rC_8004BE18/helpbox.h"
#pragma use_lmw_stmw on

extern "C" int menuSelectSnarl(void* a, Menu* b, MenuEntry* c) {
    if (c->active) {
        helpBox(b, c, lbl_8037D44C);
        return 0;
    }
    actionStateSet(&lbl_803CA870, 0x1f);
    return 5;
}
