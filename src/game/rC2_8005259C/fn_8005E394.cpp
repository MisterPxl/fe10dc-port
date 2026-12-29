#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" u8 menuIsActiveLibrary(void) {
    return lbl_804CB550 == 0x91;
}

extern "C" char* menuHelpLibrary(void) {
    return lbl_8037F67C;
}

extern "C" const char* menuCaptionLibrary(void) {
    return messageTextResolve(lbl_8037F670);
}
