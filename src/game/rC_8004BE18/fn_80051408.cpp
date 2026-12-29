#include "game/names.h"
#include "game/rC_8004BE18/decls.h"
#pragma use_lmw_stmw on

extern "C" const char* cmdChestWarningText(void) {
    return messageTextResolve(lbl_804CA2A8);
}

extern "C" int cmdChestActionState(void) {
    return 0xc;
}

extern "C" Mask cmdChestKeyKind(void) {
    Mask m;
    m.v = 0;
    m.v |= 1;
    return m;
}

extern "C" int menuIsActiveDoorOrChest(MaskObj* a) {
    if (lbl_803CA870.b16) {
        return 3;
    }
    Mask m = unitUnlockFlags(lbl_803CA870.unit);
    if ((m.v & 0x38) == 0 && !m.test(a->v60())) {
        return 3;
    }
    {
        Unit* u = lbl_803CA870.unit;
        doorOrChestTargetsScan(u, a->v60());
    }
    if (lbl_803E7320.i0 == 0) {
        return 3;
    }
    if ((m.v & 0x20) && !m.test(a->v60())) {
        return 2;
    }
    return 0;
}

extern "C" Mask cmdDoorKeyKind(void) {
    Mask m;
    m.v = 0;
    m.v |= 2;
    return m;
}

extern "C" int cmdDoorActionState(void) {
    return 0xb;
}

extern "C" const char* cmdDoorWarningText(void) {
    return messageTextResolve(lbl_804CA298);
}

extern "C" const char* menuHelpDoor(void) {
    return messageTextResolve(lbl_804CA290);
}

extern "C" const char* menuCaptionDoor(void) {
    return messageTextResolve(lbl_8037D7C0);
}

extern "C" const char* menuHelpChest(void) {
    return messageTextResolve(lbl_804CA2A0);
}

extern "C" const char* menuCaptionChest(void) {
    return messageTextResolve(lbl_8037D7CC);
}

extern "C" int menuSelectVisit(void) {
    actionStateSet(&lbl_803CA870, 0x9);
    return 0x5;
}

#if TARGET_PC
extern "C" int (*fe10_may_visit)(void* unit) = 0; /* a shop of a campaign that not everybody can enter (port/editor/campaign_shop.cpp) */
#endif
extern "C" int menuIsActiveVisit(void) {
    if (lbl_803CA870.b16) {
        return 3;
    }
    if (flagExists(&lbl_803CAB38, lbl_8037D7F0)) {
        return 3;
    }
#if TARGET_PC
    if (fe10_may_visit && !fe10_may_visit(lbl_803CA870.unit)) return 3;
#endif
    return kind5NodeExists(9, lbl_803CA870.unit->x102, lbl_803CA870.unit->y103) == 0 ? 3 : 0;
}

extern "C" const char* menuHelpVisit(void) {
    return messageTextResolve(lbl_8037D7E4);
}

extern "C" const char* menuCaptionVisit(void) {
    return messageTextResolve(lbl_8037D7D8);
}

extern "C" int menuSelectEscape(void* a, void* b) {
    actionStateSet(&lbl_803CA870, 0xe);
    menuNodeCreate(lbl_803CAA8C, b, 0);
    return 4;
}

extern "C" int menuIsActiveEscape(void) {
    if (lbl_803CA870.b16) {
        return 3;
    }
    if (flagExists(&lbl_803CAB38, lbl_8037D808)) {
        return 3;
    }
    return kind5NodeExists(0xe, lbl_803CA870.unit->x102, lbl_803CA870.unit->y103) == 0 ? 3 : 0;
}

extern "C" const char* menuHelpEscape(void) {
    return messageTextResolve(lbl_8037D7FC);
}

extern "C" const char* menuCaptionEscape(void) {
    return messageTextResolve(lbl_804CA2B0);
}

extern "C" int menuSelectArrive(void* a, void* b) {
    actionStateSet(&lbl_803CA870, 0x2a);
    menuNodeCreate(lbl_803CAA80, b, 0);
    return 4;
}

extern "C" int menuIsActiveArrive(void) {
    if (lbl_803CA870.b16) {
        return 3;
    }
    if (flagExists(&lbl_803CAB38, lbl_8037D820)) {
        return 3;
    }
    return kind5NodeCriteriaRunFirst(0x2a, lbl_803CA870.unit->x102, lbl_803CA870.unit->y103) == 0 ? 3 : 0;
}

extern "C" const char* menuHelpArrive(void) {
    return messageTextResolve(lbl_8037D814);
}

extern "C" const char* menuCaptionArrive(void) {
    return messageTextResolve(lbl_804CA2B8);
}

extern "C" int menuSelectConquer(void* a, void* b) {
    actionStateSet(&lbl_803CA870, 0xd);
    menuNodeCreate(lbl_803CAA74, b, 0);
    return 4;
}

extern "C" int menuIsActiveConquer(void) {
    Unit* u;
    if (lbl_803CA870.b16) {
        return 3;
    }
    if (flagExists(&lbl_803CAB38, lbl_8037D844)) {
        return 3;
    }
    u = lbl_803CA870.unit;
    if (skillTableFindByName(u->x12c, lbl_804CA4D8) == 0) {
        return 3;
    }
    return kind5NodeExists(0xd, u->x102, u->y103) == 0 ? 3 : 0;
}

extern "C" const char* menuHelpConquer(void) {
    return messageTextResolve(lbl_8037D838);
}

extern "C" const char* menuCaptionConquer(void) {
    return messageTextResolve(lbl_8037D82C);
}

extern "C" int menuSelectWait(void) {
    actionStateSet(&lbl_803CA870, 0x1);
    return 0x5;
}

extern "C" const char* menuHelpWait(void) {
    return messageTextResolve(lbl_8037D85C);
}

extern "C" const char* menuCaptionWait(void) {
    return messageTextResolve(lbl_8037D850);
}

extern "C" int menuPaneSlot78ReturnZero(void) {
    return 0x0;
}

extern "C" int menuPaneSlot74ReturnZero(void) {
    return 0x0;
}

extern "C" int menuPaneSlot64ReturnB4(void) {
    return 0xb4;
}

extern "C" int menuPaneSlot60Return28(void) {
    return 0x28;
}

extern "C" int menuPaneSlot5CReturn20(void) {
    return 0x20;
}

extern "C" int menuPaneSlot50Return10A(void) {
    return 0x10a;
}

extern "C" int menuPaneSlot4CReturnC(void) {
    return 0xc;
}

extern "C" int menuPaneSlot48Return1A(void) {
    return 0x1a;
}

extern "C" void menuPaneSlot18Nop(void) {
}

extern "C" int menuPaneBSlot5CReturn20(void) {
    return 0x20;
}

extern "C" void* menuPaneSelect3Sound(void) {
    return lbl_8037D8A0;
}

extern "C" void* menuPaneAttWindowCloseSound(void) {
    return lbl_8037D884;
}

extern "C" void* menuPaneAttWindowOpenSound(void) {
    return lbl_8037D868;
}

extern "C" f32 menuPaneSlot70ReturnFloat(void) {
    return lbl_804CCEA0;
}

extern "C" int menuPaneSlot54Return80(void) {
    return 0x80;
}

extern "C" int menuPaneSlot50Return110(void) {
    return 0x110;
}

extern "C" int menuPaneSlot48Return42(void) {
    return 0x42;
}

extern "C" int menuPaneCenterY(MenuOwner* o) {
    return (0x1c0 - o->v54()) >> 1;
}

extern "C" int menuPaneCenterX(MenuOwner* o) {
    return (0x260 - o->v50()) >> 1;
}

extern "C" int menuPaneSlot4CReturn4A(void) {
    return 0x50;
}

extern "C" int menuPaneBSlot64ReturnB4(void) {
    return 0xb4;
}

extern "C" int menuPaneBSlot60Return28(void) {
    return 0x28;
}

extern "C" int menuPaneSlot5CReturn1C(void) {
    return 0x1c;
}

extern "C" int menuPaneBSlot50Return10A(void) {
    return 0x10a;
}

extern "C" int menuPaneBSlot4CReturnC(void) {
    return 0xc;
}

extern "C" int menuPaneBSlot48Return1A(void) {
    return 0x1a;
}

extern "C" int menuPaneSlot98Return18(void) {
    return 0x18;
}

extern "C" int menuPaneSlot4CReturn44(void) {
    return 0x44;
}

extern "C" int menuPaneSlot64Return60(void) {
    return 0x60;
}

extern "C" int menuPaneSlot60Return190(void) {
    return 0x190;
}

extern "C" int menuPaneSlot4CReturn14(void) {
    return 0x14;
}

extern "C" int menuPaneSlot58Return78(void) {
    return 0x78;
}

extern "C" int menuPaneSlot10ReturnZero(void) {
    return 0x0;
}
