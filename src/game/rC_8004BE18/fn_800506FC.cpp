#include "game/names.h"
#include "game/rC_8004BE18/decls.h"
#pragma use_lmw_stmw on

extern "C" int menuSelectFairness(void) {
    actionStateSet(&lbl_803CA870, 0x16);
    return 0x5;
}

extern "C" const char* menuHelpFairness(void) {
    return messageTextResolve(lbl_8037D688);
}

extern "C" const char* menuCaptionFairness(void) {
    return messageTextResolve(lbl_8037D678);
}
