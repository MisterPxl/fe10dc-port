#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" u8 menuIsActiveWeaponShop(void* p) {
    u8 r;
    if (shopPersonLookupWeapon(p) == 0) {
        r = 2;
    } else {
        r = lbl_804CB550 == 0x88;
    }
    return r;
}

extern "C" char* menuHelpWeaponShop(void) {
    return lbl_8037F534;
}

extern "C" const char* menuCaptionWeaponShop(void) {
    return messageTextResolve(lbl_8037F528);
}
