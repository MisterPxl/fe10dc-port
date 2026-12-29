#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" int menuSelectEditSkill(void* a, Menu* m, MenuEntry* e) {
    if (e->active == 2) {
        MenuBox* b = (MenuBox*)m;
        procBasePopupHelpSpawn(lbl_8037F61C, m, b->x + e->x, b->y + e->y);
        return 0;
    }
    actionStateSet(&lbl_803CA870, 0x8e);
    lbl_804CB550 = 0x8e;
    return 5;
}
