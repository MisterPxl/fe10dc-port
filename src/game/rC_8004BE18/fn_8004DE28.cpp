#include "game/names.h"
#include "game/rC_8004BE18/decls.h"
#pragma use_lmw_stmw on

extern "C" int menuIsActiveSnarl(void) {
    return 0x3;
}

extern "C" const char* menuHelpSnarl(void) {
    return messageTextResolve(lbl_804CA210);
}

extern "C" const char* menuCaptionSnarl(void) {
    return messageTextResolve(lbl_804CA208);
}

extern "C" int menuSelectHeaven(void) {
    actionStateSet(&lbl_803CA870, 0x22);
    return 0x5;
}
