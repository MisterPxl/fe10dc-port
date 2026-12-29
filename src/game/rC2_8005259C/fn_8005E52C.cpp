#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" u8 menuIsActiveConversationAlt(ObjB4* a) {
    int r;
    switch (procFindByScript(lbl_8037E248)->state40) {
    case 2:
    case 4:
    case 6:
        break;
    default:
        return 3;
    }
    if (nodeTableFindByName(lbl_804CA368)) {
        return 3;
    }
    r = conversationAnyAvailable();
    a->b4 = r;
    if (r == 0) {
        return 2;
    }
    return lbl_804CB550 == 0x90;
}

extern "C" char* menuHelpConversationAlt(void) {
    return lbl_8037F658;
}

extern "C" const char* menuCaptionConversationAlt(void) {
    return messageTextResolve(lbl_8037F644);
}

extern "C" int menuSelectBaseSupport(void) {
    actionStateSet(&lbl_803CA870, 0x8f);
    lbl_804CB550 = 0x8f;
    return 5;
}

extern "C" u8 menuIsActiveBaseSupport(void) {
    return lbl_804CB550 == 0x8f;
}

extern "C" char* menuHelpBaseSupport(void) {
    return lbl_804CA360;
}

extern "C" const char* menuCaptionBaseSupport(void) {
    return messageTextResolve(lbl_8037F634);
}
