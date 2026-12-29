#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" u8 menuIsActiveForge(void* p) {
    u8 r;
    if (shopPersonLookupForge(p) == 0) {
        r = 2;
    } else {
        r = lbl_804CB550 == 0x8b;
    }
    return r;
}

extern "C" char* menuHelpForge(void) {
    return lbl_8037F5B8;
}

extern "C" const char* menuCaptionForge(void) {
    return messageTextResolve(lbl_8037F5AC);
}
