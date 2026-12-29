#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" u8 menuIsActiveConversation(ObjB4* a) {
    int r;
    switch (procFindByScript(lbl_8037E248)->state40) {
    case 5:
    case 6:
        break;
    default:
        return 3;
    }
    r = conversationAnyAvailable();
    a->b4 = r;
    if (r == 0) {
        return 2;
    }
    return lbl_804CB550 == 0x84;
}

extern "C" char* menuHelpConversation(void) {
    return lbl_8037F448;
}

extern "C" const char* menuCaptionConversation(void) {
    return messageTextResolve(lbl_8037F434);
}

extern "C" int menuSelectManageItems(void) {
    actionStateSet(&lbl_803CA870, 0x83);
    lbl_804CB550 = 0x83;
    return 5;
}

extern "C" u8 menuIsActiveManageItems(void) {
    switch (procFindByScript(lbl_8037E248)->state40) {
    default:
        return 3;
    case 1:
    case 5:
    case 6:
        return lbl_804CB550 == 0x83;
    }
}

extern "C" char* menuHelpManageItems(void) {
    return lbl_8037F428;
}

extern "C" const char* menuCaptionManageItems(void) {
    return messageTextResolve(lbl_8037F418);
}

extern "C" int menuSelectViewMap(void) {
    actionStateSet(&lbl_803CA870, 0x82);
    lbl_804CB550 = 0x82;
    return 5;
}

extern "C" int menuIsActiveViewMap(void) {
    return 0x3;
}

extern "C" char* menuHelpViewMap(void) {
    return lbl_8037F408;
}

extern "C" const char* menuCaptionViewMap(void) {
    return messageTextResolve(lbl_8037F3FC);
}

extern "C" int menuSelectReposition(void) {
    actionStateSet(&lbl_803CA870, 0x81);
    lbl_804CB550 = 0x81;
    return 5;
}

extern "C" u8 menuIsActiveReposition(void) {
    switch (procFindByScript(lbl_8037E248)->state40) {
    default:
        return 3;
    case 1:
    case 2:
    case 3:
    case 6:
        return lbl_804CB550 == 0x81;
    }
}

extern "C" char* menuHelpReposition(void) {
    return lbl_8037F3EC;
}

extern "C" const char* menuCaptionReposition(void) {
    return messageTextResolve(lbl_8037F3DC);
}

extern "C" int menuSelectChooseUnits(void) {
    actionStateSet(&lbl_803CA870, 0x80);
    lbl_804CB550 = 0x80;
    return 5;
}

extern "C" u8 menuIsActiveChooseUnits(void) {
    switch (procFindByScript(lbl_8037E248)->state40) {
    default:
        return 3;
    case 1:
    case 2:
    case 3:
    case 4:
    case 6:
        return lbl_804CB550 == 0x80;
    }
}

extern "C" char* menuHelpChooseUnits(void) {
    return lbl_8037F3CC;
}

extern "C" const char* menuCaptionChooseUnits(void) {
    return messageTextResolve(lbl_8037F3BC);
}
