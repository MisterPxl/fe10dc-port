#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" u8 menuIsActiveBeginBattle(void) {
    switch (procFindByScript(lbl_8037E248)->state40) {
    default:
        return 3;
    case 1:
    case 2:
    case 3:
    case 6:
        return lbl_804CB550 == 0x9a;
    }
}

extern "C" char* menuHelpBeginBattle(void) {
    return lbl_8037F768;
}

extern "C" const char* menuCaptionBeginBattle(void) {
    return messageTextResolve(lbl_8037F758);
}
