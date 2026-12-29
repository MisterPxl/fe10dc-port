#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" u8 menuIsActiveFight(void) {
    switch (procFindByScript(lbl_8037E248)->state40) {
    case 4:
    case 5:
        break;
    default:
        return 3;
    }
    return lbl_804CB550 == 0x9a;
}

extern "C" char* menuHelpFight(void) {
    return lbl_8037F784;
}

extern "C" const char* menuCaptionFight(void) {
    return messageTextResolve(lbl_8037F774);
}

extern "C" int menuSelectBeginBattle(void* a, Menu* m) {
    u8 one = 1;
    ((u8*)m->proc)[0x50] = one;
    actionStateSet(&lbl_803CA870, 0x9a);
    lbl_804CB550 = 0x9a;
    return 5;
}
