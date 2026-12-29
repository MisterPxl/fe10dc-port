#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" u8 menuIsActiveSave(void) {
    if (!(lbl_804CB700 & 0x10) && saveSystemHeaderIsValid(saveSystemBlockAddress()) == 0) {
        return 2;
    }
    return lbl_804CB550 == 0x99;
}

extern "C" char* menuHelpSave(void) {
    return lbl_8037F738;
}

extern "C" const char* menuCaptionSave(void) {
    return messageTextResolve(lbl_8037F72C);
}

extern "C" int menuSelectEnv(void) {
    actionStateSet(&lbl_803CA870, 0x98);
    lbl_804CB550 = 0x98;
    return 5;
}

extern "C" u8 menuIsActiveEnv(void) {
    return lbl_804CB550 == 0x98;
}

extern "C" char* menuHelpEnv(void) {
    return lbl_8037F720;
}

extern "C" const char* menuCaptionEnv(void) {
    return messageTextResolve(lbl_8037F710);
}

extern "C" int menuSelectStatus(void) {
    actionStateSet(&lbl_803CA870, 0x97);
    lbl_804CB550 = 0x97;
    return 5;
}

extern "C" u8 menuIsActiveStatus(void) {
    switch (procFindByScript(lbl_8037E248)->state40) {
    default:
        return 3;
    case 1:
    case 2:
    case 3:
    case 4:
    case 6:
        return lbl_804CB550 == 0x97;
    }
}

extern "C" char* menuHelpStatus(void) {
    return lbl_8037F704;
}

extern "C" const char* menuCaptionStatus(void) {
    return messageTextResolve(lbl_8037F6F4);
}

extern "C" int menuSelectToBase(void) {
    actionStateSet(&lbl_803CA870, 0x96);
    lbl_804CB550 = 0x96;
    return 5;
}

extern "C" u8 menuIsActiveToBase(void) {
    if (residentSymbolFind(lbl_8037F6E8) == 0) {
        return 3;
    }
    if (fn_802912A4(gameDataCurrentChapterRecord(&lbl_803CAB38)->name, lbl_804CA370, 5) == 0) {
        return 3;
    }
    if (gameDataAnyFlagBit3To5(&lbl_803CAB38)) {
        return 3;
    }
    switch (procFindByScript(lbl_8037E248)->state40) {
    default:
        return 3;
    case 1:
    case 6:
        return lbl_804CB550 == 0x96;
    }
}

extern "C" char* menuHelpToBase(void) {
    return lbl_8037F6DC;
}

extern "C" const char* menuCaptionToBase(void) {
    return messageTextResolve(lbl_8037F6D0);
}
