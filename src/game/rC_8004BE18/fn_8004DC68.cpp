#include "game/names.h"
#include "game/rC_8004BE18/decls.h"
#pragma use_lmw_stmw on

extern "C" int menuSelectMetamor(void) {
    actionStateSet(&lbl_803CA870, 0x3d);
    return 0x5;
}

extern "C" const char* menuHelpMetamor(void) {
    return messageTextResolve(lbl_8037D424);
}

extern "C" const char* menuCaptionMetamor(void) {
    return messageTextResolve(lbl_8037D418);
}

extern "C" int menuIsActiveHealingHand(void) {
    if (lbl_803CA870.b16) {
        return 3;
    }
    if (skillTableHasName(lbl_803CA870.unit->x12c, lbl_804CA62C) == 0) {
        return 3;
    }
    healingHandTargetsScan(lbl_803CA870.unit);
    return lbl_803E7320.i0 == 0 ? 3 : 0;
}

extern "C" int menuSelectHealingHand(void) {
    actionStateSet(&lbl_803CA870, 0x3c);
    return 0x5;
}

extern "C" const char* menuHelpHealingHand(void) {
    return messageTextResolve(lbl_8037D440);
}

extern "C" const char* menuCaptionHealingHand(void) {
    return messageTextResolve(lbl_8037D430);
}
