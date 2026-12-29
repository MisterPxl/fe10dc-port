#include "game/names.h"
#include "game/rC_8004BE18/decls.h"
#pragma use_lmw_stmw on

extern "C" int menuSelectGamble(void) {
    actionStateSet(&lbl_803CA870, 0x15);
    return 0x5;
}

extern "C" const char* menuHelpGamble(void) {
    return messageTextResolve(lbl_8037D6A0);
}

extern "C" const char* menuCaptionGamble(void) {
    return messageTextResolve(lbl_8037D694);
}

extern "C" int menuIsActiveBreakObject(Bytes8* a) {
    int i;
    if (lbl_803CA870.b16) {
        return 3;
    }
    for (i = 0; i < 7; i++) {
        ItemSlot* s = cmdItem(i);
        if (s == 0 || s->data == 0) {
            break;
        }
        if ((itemSlotAttrsPtr(s)->flags4 & 1) && (itemSlotAttrsPtr(s)->flags4 & 0x10) == 0 &&
            unitCanUseWeaponItem(lbl_803CA870.unit, s->data)) {
            weaponRangeTilesVisit(lbl_803CA870.unit, s->data);
            if (lbl_803E7320.i0) {
                a->b[4] = pairListFirstTerrainGroup(&lbl_803E7320);
                return 0;
            }
        }
    }
    return 3;
}

extern "C" int menuSelectBreakObject(void) {
    actionStateSet(&lbl_803CA870, 0x28);
    return 0x5;
}

extern "C" const char* menuHelpBreakObject(Bytes8* p) {
    switch (p->b[4]) {
    case 0xb1:
        return messageTextResolve(lbl_8037D700);
    case 0xb6:
        return messageTextResolve(lbl_8037D6F4);
    case 0x71:
        return messageTextResolve(lbl_8037D6E8);
    default:
        return messageTextResolve(lbl_8037D6DC);
    }
}

extern "C" const char* menuCaptionBreakObject(Bytes8* p) {
    switch (p->b[4]) {
    case 0xb1:
        return messageTextResolve(lbl_8037D6D0);
    case 0xb6:
        return messageTextResolve(lbl_8037D6C4);
    case 0x71:
        return messageTextResolve(lbl_8037D6B8);
    default:
        return messageTextResolve(lbl_8037D6AC);
    }
}

extern "C" int menuSelectAttack(void) {
    actionStateSet(&lbl_803CA870, 0xf);
    return 0x5;
}

extern "C" const char* menuHelpAttack(void) {
    return messageTextResolve(lbl_8037D718);
}

extern "C" const char* menuCaptionAttack(void) {
    return messageTextResolve(lbl_8037D70C);
}

extern "C" int menuSelectItem(void) {
    actionStateSet(&lbl_803CA870, 0x2);
    return 0x5;
}

extern "C" int menuIsActiveItem(void) {
    if (lbl_803CA870.b16) {
        return 3;
    }
    if (unitInventoryIsEmpty(lbl_803CA870.unit)) {
        return 3;
    }
    if (flagExists(&lbl_803CAB38, lbl_8037D73C)) {
        return 3;
    }
    return 0;
}

extern "C" const char* menuHelpItem(void) {
    return messageTextResolve(lbl_804CA280);
}

extern "C" const char* menuCaptionItem(void) {
    return messageTextResolve(lbl_8037D730);
}
