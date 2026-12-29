#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" u8 menuIsActiveEditSkill(void) {
    switch (procFindByScript(lbl_8037E248)->state40) {
    case 3:
        return 2;
    default:
        return 3;
    case 2:
    case 6:
        return lbl_804CB550 == 0x8e;
    }
}

extern "C" char* menuHelpEditSkill(void) {
    return lbl_8037F610;
}

extern "C" const char* menuCaptionEditSkill(void) {
    return messageTextResolve(lbl_8037F600);
}

extern "C" int menuSelectAssignExp(void) {
    actionStateSet(&lbl_803CA870, 0x8d);
    lbl_804CB550 = 0x8d;
    return 5;
}

extern "C" u8 menuIsActiveAssignExp(void) {
    return lbl_804CB550 == 0x8d;
}

extern "C" char* menuHelpAssignExp(void) {
    return lbl_804CA358;
}

extern "C" const char* menuCaptionAssignExp(void) {
    return messageTextResolve(lbl_8037F5F0);
}
