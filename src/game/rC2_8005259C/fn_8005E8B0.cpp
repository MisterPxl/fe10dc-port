#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" u8 menuIsActiveEducate(void) {
    return lbl_804CB550 == 0x8c;
}

extern "C" char* menuHelpEducate(void) {
    return lbl_8037F5E4;
}

extern "C" const char* menuCaptionEducate(void) {
    return messageTextResolve(lbl_8037F5D8);
}
