#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" u8 menuIsActiveShop(void) {
    u8 r;
    switch (procFindByScript(lbl_8037E248)->state40) {
    case 4:
    case 6:
        break;
    default:
        return 3;
    }
    if (shopPersonLookup() == 0) {
        r = 2;
    } else {
        r = lbl_804CB550 == 0x87;
    }
    return r;
}

extern "C" char* menuHelpShop(void) {
    return lbl_8037F4A0;
}

extern "C" const char* menuCaptionShop(void) {
    return messageTextResolve(lbl_8037F494);
}

extern "C" int menuSelectManage(void) {
    actionStateSet(&lbl_803CA870, 0x86);
    lbl_804CB550 = 0x86;
    return 5;
}

extern "C" u8 menuIsActiveManage(void) {
    return lbl_804CB550 == 0x86;
}

extern "C" char* menuHelpManage(void) {
    return lbl_8037F488;
}

extern "C" const char* menuCaptionManage(void) {
    return messageTextResolve(lbl_8037F478);
}
