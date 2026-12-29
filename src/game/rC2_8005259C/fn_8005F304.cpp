#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" u8 menuIsActiveOutfit(void) {
    switch (procFindByScript(lbl_8037E248)->state40) {
    default:
        return 3;
    case 2:
    case 3:
    case 4:
    case 6:
        return lbl_804CB550 == 0x85;
    }
}

extern "C" char* menuHelpOutfit(void) {
    return lbl_8037F46C;
}

extern "C" const char* menuCaptionOutfit(void) {
    return messageTextResolve(lbl_8037F460);
}
