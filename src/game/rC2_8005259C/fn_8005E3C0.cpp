#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" int menuSelectBaseConversation(void* a, Menu* m, MenuEntry* e) {
    if (e->active == 2) {
        MenuBox* b = (MenuBox*)m;
        procBasePopupHelpSpawn(lbl_8037F664, m, b->x + e->x, b->y + e->y);
        return 0;
    }
    actionStateSet(&lbl_803CA870, 0x90);
    lbl_804CB550 = 0x90;
    return 5;
}
