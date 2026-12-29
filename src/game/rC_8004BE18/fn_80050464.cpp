#include "game/names.h"
#include "game/rC_8004BE18/decls.h"
#pragma use_lmw_stmw on

extern "C" int menuSelectWarmup(void) {
    actionStateSet(&lbl_803CA870, 0x41);
    return 0x5;
}

extern "C" const char* menuHelpWarmup(void) {
    return messageTextResolve(lbl_8037D66C);
}

extern "C" const char* menuCaptionWarmup(void) {
    return messageTextResolve(lbl_8037D660);
}
