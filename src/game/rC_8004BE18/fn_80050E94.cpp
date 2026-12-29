#include "game/names.h"
#include "game/rC_8004BE18/decls.h"
#pragma use_lmw_stmw on

extern "C" int menuIsActiveGreet(void) {
    u8 v;
    if (lbl_803CA870.b16) {
        return 3;
    }
    v = lbl_803CAB38.b10;
    if (v != 0 && v < 5) {
        return 3;
    }
    adjacentScanSupportPartner(lbl_803CA870.unit);
    if (lbl_803E7320.i0 == 0) {
        return 3;
    }
    return unitPairBothFreeToAct(lbl_803CA870.unit, 0) ? 0 : 2;
}

extern "C" const char* menuHelpGreet(void) {
    return messageTextResolve(lbl_8037D754);
}

extern "C" const char* menuCaptionGreet(void) {
    return messageTextResolve(lbl_8037D748);
}
