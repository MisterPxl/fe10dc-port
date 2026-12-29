#include "game/names.h"
#include "game/rC_8004BE18/decls.h"
#pragma use_lmw_stmw on

extern "C" int menuIsActiveDrop(void) {
    ItemSlot* s = selectedItemSlotAddress(&lbl_803CA870);
    return (dataFlagB(s) || slotF4(s)) ? 2 : 0;
}

extern "C" const char* menuHelpDrop(void) {
    return messageTextResolve(lbl_8037D30C);
}

extern "C" const char* menuCaptionDrop(void) {
    return messageTextResolve(lbl_8037D300);
}

extern "C" const char* menuHelpTrade(void) {
    return messageTextResolve(lbl_8037D494);
}

extern "C" const char* menuCaptionTrade(void) {
    return messageTextResolve(lbl_8037D488);
}
