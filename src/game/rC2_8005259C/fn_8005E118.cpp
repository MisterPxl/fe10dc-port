#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" int menuSelectPcChart(void) {
    actionStateSet(&lbl_803CA870, 0x95);
    lbl_804CB550 = 0x95;
    return 5;
}

extern "C" u8 menuIsActivePcChart(void) {
    return lbl_804CB550 == 0x95;
}

extern "C" char* menuHelpPcChart(void) {
    return lbl_8037F6C4;
}

extern "C" const char* menuCaptionPcChart(void) {
    return messageTextResolve(lbl_8037F6B8);
}

extern "C" int menuSelectDict(void) {
    actionStateSet(&lbl_803CA870, 0x94);
    lbl_804CB550 = 0x94;
    return 5;
}

extern "C" u8 menuIsActiveDict(void) {
    return lbl_804CB550 == 0x94;
}

extern "C" char* menuHelpDict(void) {
    return lbl_8037F6AC;
}

extern "C" const char* menuCaptionDict(void) {
    return messageTextResolve(lbl_8037F6A0);
}

extern "C" int menuSelectBattleResult(void* a, Menu* m, MenuEntry* e) {
    if (e->active == 2) {
        return 0x10;
    }
    actionStateSet(&lbl_803CA870, 0x92);
    lbl_804CB550 = 0x92;
    return 5;
}

extern "C" u8 menuIsActiveBattleResult(void) {
    if (warRecordFirstFreeSlot((u8*)&lbl_803CAB38 + 0x554) <= 0) {
        return 2;
    }
    return lbl_804CB550 == 0x92;
}

extern "C" char* menuHelpBattleResult(void) {
    return lbl_8037F694;
}

extern "C" const char* menuCaptionBattleResult(void) {
    return messageTextResolve(lbl_8037F688);
}
