#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" u8 menuIsActiveSecretShop(void* p) {
    u8 r;
    if (shopPersonLookupSell(p) == 0) {
        r = 2;
    } else {
        r = lbl_804CB550 == 0x8a;
    }
    return r;
}

extern "C" char* menuHelpSecretShop(void) {
    return lbl_8037F58C;
}

extern "C" const char* menuCaptionSecretShop(void) {
    return messageTextResolve(lbl_8037F580);
}
