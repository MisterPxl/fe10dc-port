#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" u8 menuIsActiveItemShop(void* p) {
    u8 r;
    if (shopPersonLookupItem(p) == 0) {
        r = 2;
    } else {
        r = lbl_804CB550 == 0x89;
    }
    return r;
}

extern "C" char* menuHelpItemShop(void) {
    return lbl_8037F560;
}

extern "C" const char* menuCaptionItemShop(void) {
    return messageTextResolve(lbl_8037F554);
}
