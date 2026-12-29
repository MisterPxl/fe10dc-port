#include "game/names.h"
#include "game/rC_8004BE18/decls.h"
#pragma use_lmw_stmw on

extern "C" const char* menuHelpEarth(void) {
    return messageTextResolve(lbl_804CA228);
}

extern "C" const char* menuCaptionEarth(void) {
    return messageTextResolve(lbl_804CA224);
}

extern "C" int menuIsActiveTradeAlt(void) {
    if (lbl_803CA870.b16) {
        return 3;
    }
    if (lbl_803CA870.b28 & 2) {
        return 3;
    }
    if (flagExists(&lbl_803CAB38, lbl_8037D4A0)) {
        return 3;
    }
    adjacentScanTradePartners(lbl_803CA870.unit, -1);
    return lbl_803E7320.i0 ? 0 : 3;
}

extern "C" int menuSelectTradeAlt(void) {
    actionStateSet(&lbl_803CA870, 0x6);
    return 0x5;
}

extern "C" int menuSelectCallReinforcements(void* a, void* b) {
    actionStateSet(&lbl_803CA870, 0x21);
    menuNodeCreate(lbl_803CAA98, b, 0);
    return 4;
}

extern "C" int menuIsActiveCallReinforcements(void) {
    return 0x3;
}

extern "C" const char* menuHelpCallReinforcements(void) {
    return messageTextResolve(lbl_804CA230);
}

extern "C" const char* menuCaptionCallReinforcements(void) {
    return messageTextResolve(lbl_8037D4AC);
}

extern "C" int menuSelectSteal(void) {
    actionStateSet(&lbl_803CA870, 0x11);
    return 0x5;
}

extern "C" int menuIsActiveSteal(void) {
    if (lbl_803CA870.b16) {
        return 3;
    }
    if (unitHas(lbl_804CA5C0) == 0) {
        return 3;
    }
    if (flagExists(&lbl_803CAB38, lbl_8037D4D0)) {
        return 3;
    }
    stealTargetsScan(lbl_803CA870.unit);
    return lbl_803E7320.i0 ? 0 : 3;
}

extern "C" const char* menuHelpSteal(void) {
    return messageTextResolve(lbl_8037D4C4);
}

extern "C" const char* menuCaptionSteal(void) {
    return messageTextResolve(lbl_8037D4B8);
}

extern "C" int menuSelectGaldr(ProcBase* a, void* b) {
    noticePopupAdd(a->v0c(), 0, 0x28, 0);
    menuGaldrListWindowOpen(b);
    return 4;
}

extern "C" const char* menuCaptionGaldr(void) {
    return messageTextResolve(lbl_8037D4DC);
}

extern "C" int menuIsActiveGaldr(void) {
    if (lbl_803CA870.b16) {
        return 3;
    }
    if (flagExists(&lbl_803CAB38, lbl_8037D4F4)) {
        return 3;
    }
    return menuGaldrAnyActive() ? 0 : 3;
}

extern "C" const char* menuHelpGaldr(void) {
    return messageTextResolve(lbl_8037D4E8);
}

extern "C" int menuSelectTake(void) {
    actionStateSet(&lbl_803CA870, 0x1d);
    return 0x5;
}

extern "C" int menuIsActiveTake(void) {
    if (lbl_803CA870.b28 & 4) {
        return 3;
    }
    if (lbl_803CA870.b16) {
        return 3;
    }
    if (lbl_803CA870.unit->flags10c & 2) {
        return 3;
    }
    if (flagExists(&lbl_803CAB38, lbl_8037D50C)) {
        return 3;
    }
    takeTargetsScan(lbl_803CA870.unit);
    return lbl_803E7320.i0 ? 0 : 3;
}

extern "C" const char* menuHelpTake(void) {
    return messageTextResolve(lbl_804CA238);
}

extern "C" const char* menuCaptionTake(void) {
    return messageTextResolve(lbl_8037D500);
}

extern "C" int menuTakeSlot20ReturnZero(void) {
    return 0x0;
}

extern "C" int menuSelectGive(void) {
    actionStateSet(&lbl_803CA870, 0x1c);
    return 0x5;
}

extern "C" int menuIsActiveGive(void) {
    Unit* u;
    u32 f;
    if (lbl_803CA870.b28 & 4) {
        return 3;
    }
    if (lbl_803CA870.b16) {
        return 3;
    }
    if (flagExists(&lbl_803CAB38, lbl_8037D524)) {
        return 3;
    }
    u = lbl_803CA870.unit;
    f = u->flags10c;
    if ((f & 2) == 0) {
        return 3;
    }
    if (f & 0x100000) {
        return 3;
    }
    giveTargetsScan(u);
    return lbl_803E7320.i0 ? 0 : 3;
}

extern "C" const char* menuHelpGive(void) {
    return messageTextResolve(lbl_804CA240);
}

extern "C" const char* menuCaptionGive(void) {
    return messageTextResolve(lbl_8037D518);
}

extern "C" int menuGiveSlot20ReturnZero(void) {
    return 0x0;
}

extern "C" int menuSelectRod(void) {
    actionStateSet(&lbl_803CA870, 0x10);
    return 0x5;
}

extern "C" int menuIsActiveRod(void) {
    Unit* u;
    int i;
    ItemSlot* s;
    if (lbl_803CA870.b16) {
        return 3;
    }
    u = lbl_803CA870.unit;
    if (flagExists(&lbl_803CAB38, lbl_804CA258)) {
        return 3;
    }
    for (i = 0, s = u->items; i < 7; i++, s++) {
        if (s == 0 || s->data == 0) {
            break;
        }
        if (unitCanUseStaffItem(u, s->data) && itemUseEffectCanUse(lbl_803CA870.unit, s->data)) {
            return 0;
        }
    }
    return 3;
}

extern "C" const char* menuHelpRod(void) {
    return messageTextResolve(lbl_8037D530);
}

extern "C" const char* menuCaptionRod(void) {
    return messageTextResolve(lbl_804CA250);
}

extern "C" int menuRodSlot20ReturnZero(void) {
    return 0x0;
}

extern "C" char* menuIdRod(void) {
    return lbl_804CA248;
}

extern "C" int menuSelectDropoff(void) {
    actionStateSet(&lbl_803CA870, 0x1b);
    return 0x5;
}

extern "C" int menuIsActiveDropoff(void) {
    if (lbl_803CA870.b16) {
        return 3;
    }
    if (lbl_803CA870.unit->f8 == 0) {
        return 3;
    }
    if (lbl_803CA870.unit->flags10c & 0x100000) {
        return 3;
    }
    if (flagExists(&lbl_803CAB38, lbl_8037D560)) {
        return 3;
    }
    dropOffTilesScan(lbl_803CA870.unit);
    return lbl_803E7320.i0 ? 0 : 3;
}

extern "C" const char* menuHelpDropoff(void) {
    return messageTextResolve(lbl_8037D554);
}

extern "C" const char* menuCaptionDropoff(void) {
    return messageTextResolve(lbl_8037D548);
}

extern "C" int menuDropoffSlot20ReturnZero(void) {
    return 0x0;
}

extern "C" void* menuIdDropoff(void) {
    return lbl_8037D53C;
}

extern "C" int menuSelectRescue(void) {
    actionStateSet(&lbl_803CA870, 0x1a);
    return 0x5;
}

extern "C" int menuIsActiveRescue(void) {
    if (lbl_803CA870.b16) {
        return 3;
    }
    if (lbl_803CA870.unit->flags10c & 6) {
        return 3;
    }
    if (flagExists(&lbl_803CAB38, lbl_8037D5A8)) {
        return 3;
    }
    rescueTargetsScan(lbl_803CA870.unit);
    return lbl_803E7320.i0 ? 0 : 3;
}

extern "C" const char* menuHelpRescue(void) {
    if (unitHas(lbl_804CA6D8)) {
        return messageTextResolve(lbl_8037D59C);
    }
    return messageTextResolve(lbl_8037D590);
}

extern "C" const char* menuCaptionRescue(void) {
    if (unitHas(lbl_804CA6D8)) {
        return messageTextResolve(lbl_8037D584);
    }
    return messageTextResolve(lbl_8037D578);
}

extern "C" int menuRescueSlot20ReturnZero(void) {
    return 0x0;
}

extern "C" void* menuIdRescue(void) {
    return lbl_8037D56C;
}

extern "C" int menuSelectCatch(void) {
    actionStateSet(&lbl_803CA870, 0x19);
    return 0x5;
}

extern "C" int menuIsActiveCatch(void) {
    if (lbl_803CA870.b16) {
        return 3;
    }
    if (unitHas(lbl_804CA678) == 0) {
        return 3;
    }
    if (lbl_803CA870.unit->flags10c & 6) {
        return 3;
    }
    if (flagExists(&lbl_803CAB38, lbl_8037D5D8)) {
        return 3;
    }
    catchTargetsScan(lbl_803CA870.unit);
    return lbl_803E7320.i0 ? 0 : 3;
}

extern "C" const char* menuHelpCatch(void) {
    return messageTextResolve(lbl_8037D5CC);
}

extern "C" const char* menuCaptionCatch(void) {
    return messageTextResolve(lbl_8037D5C0);
}

extern "C" int menuCatchSlot20ReturnZero(void) {
    return 0x0;
}

extern "C" void* menuIdCatch(void) {
    return lbl_8037D5B4;
}

extern "C" int menuSelectSmite(void) {
    actionStateSet(&lbl_803CA870, 0x14);
    return 0x5;
}

extern "C" int menuIsActiveSmite(void) {
    if (unitHas(lbl_804CA6F8) == 0) {
        return 3;
    }
    if (lbl_803CA870.b16) {
        return 3;
    }
    if (flagExists(&lbl_803CAB38, lbl_8037D600)) {
        return 3;
    }
    smiteShoveTargetsScan(lbl_803CA870.unit, 2);
    return lbl_803E7320.i0 ? 0 : 3;
}

extern "C" const char* menuHelpSmite(void) {
    return messageTextResolve(lbl_804CA260);
}

extern "C" const char* menuCaptionSmite(void) {
    return messageTextResolve(lbl_8037D5F4);
}

extern "C" int menuSmiteSlot20ReturnZero(void) {
    return 0x0;
}

extern "C" void* menuIdSmite(void) {
    return lbl_8037D5E8;
}

extern "C" int menuSelectShove(void) {
    actionStateSet(&lbl_803CA870, 0x13);
    return 0x5;
}

extern "C" int menuIsActiveShove(void) {
    if (unitHas(lbl_804CA5BC) == 0) {
        return 3;
    }
    if (lbl_803CA870.b16) {
        return 3;
    }
    if (flagExists(&lbl_803CAB38, lbl_8037D628)) {
        return 3;
    }
    smiteShoveTargetsScan(lbl_803CA870.unit, 1);
    return lbl_803E7320.i0 ? 0 : 3;
}

extern "C" const char* menuHelpShove(void) {
    return messageTextResolve(lbl_804CA268);
}

extern "C" const char* menuCaptionShove(void) {
    return messageTextResolve(lbl_8037D61C);
}

extern "C" void* menuIdShove(void) {
    return lbl_8037D610;
}

extern "C" int menuBallistaOverlayStop(void) {
    moveLimitViewStop();
    return 0x0;
}
