#include "game/names.h"
#include "game/rC_8004BE18/decls.h"
#pragma use_lmw_stmw on

extern "C" const char* menuHelpHeaven(void) {
    return messageTextResolve(lbl_804CA21C);
}

extern "C" const char* menuCaptionHeaven(void) {
    return messageTextResolve(lbl_804CA218);
}

extern "C" int menuSelectEarth(void) {
    actionStateSet(&lbl_803CA870, 0x23);
    return 0x5;
}
