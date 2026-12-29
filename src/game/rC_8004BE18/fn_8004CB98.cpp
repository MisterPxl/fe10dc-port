#include "game/names.h"
#include "game/rC_8004BE18/decls.h"
#pragma use_lmw_stmw on

extern "C" const char* menuHelpUnequip(void) {
    return messageTextResolve(lbl_8037D324);
}

extern "C" const char* menuCaptionUnequip(void) {
    return messageTextResolve(lbl_8037D318);
}

extern "C" int menuSelectEquip(void* a, Menu* b, MenuEntry* c) {
    if (c->active) {
        return 0x10;
    }
    soundSfxStart(lbl_8037D35C, 0.0f);
    unitEquipItem(lbl_803CA870.unit, lbl_803CA870.itemIdx);
    if (lbl_803CA870.itemIdx < 7) {
        MenuProc* p = b->proc;
        p->a6 = unitEquippedWeaponIndex(lbl_803CA870.unit);
    }
    if ((lbl_803CA870.unit->flags10c & 0x800000) ||
        (itemSlotAttrsPtr(selectedItemSlotAddress(&lbl_803CA870))->flags0 & 0x100)) {
        spriteCreateActive(lbl_8037B348, b->proc);
    }
    refreshProc(b->proc);
    return 5;
}

extern "C" int menuIsActiveEquip(void) {
    ItemSlot* s = selectedItemSlotAddress(&lbl_803CA870);
    ItemData* d = s->data;
    Unit* u = lbl_803CA870.unit;
    if (s->f7) {
        return 3;
    }
    return unitCanUseWeaponOrStaff(u, d) ? 0 : 3;
}

extern "C" const char* menuHelpEquip(void) {
    return messageTextResolve(lbl_8037D350);
}

extern "C" const char* menuCaptionEquip(void) {
    return messageTextResolve(lbl_8037D344);
}

extern "C" int menuSelectUse(void* a, void* b, MenuEntry* c) {
    if (c->active) {
        return 0x10;
    }
    actionStateSet(&lbl_803CA870, 4);
    return 6;
}

extern "C" int menuIsActiveUse(void) {
    ItemSlot* s = selectedItemSlotAddress(&lbl_803CA870);
    ItemData* d = s->data;
    Unit* u = lbl_803CA870.unit;
    if (getItemType(d) == 0xb) {
        return 3;
    }
    if (itemUseEffectUsableNow(u, d)) {
        return 0;
    }
    return itemIsMenuUsable(u, d) ? 2 : 3;
}

extern "C" const char* menuHelpUse(void) {
    return messageTextResolve(lbl_8037D37C);
}

extern "C" const char* menuCaptionUse(void) {
    return messageTextResolve(lbl_8037D370);
}

extern "C" int staffListRowSelect(void* a, void* b, MenuEntry* c) {
    if (c->active == 2) {
        return 0x10;
    }
    unitEquipItem(lbl_803CA870.unit, c->index);
    lbl_803CA870.itemIdx = unitEquippedWeaponIndex(lbl_803CA870.unit);
    return 5;
}

extern "C" int staffListRowState(void* a, void* b, u32 idx) {
    ItemSlot* s = &lbl_803CA870.unit->items[idx];
    if (s == 0 || s->data == 0) {
        return 3;
    }
    if ((itemSlotAttrsPtr(s)->flags4 & 0x11) == 0) {
        return 3;
    }
    return (unitStaffItemUsableCheck(lbl_803CA870.unit, s->data) == 0) + 1;
}

extern "C" int ballistaListOverlayStop(void) {
    moveLimitViewStop();
    return 0x0;
}

#if TARGET_PC
extern "C" int ballistaListOverlayStart(void* a, void* b, void* c) {
#else
extern "C" int ballistaListOverlayStart(void) {
#endif
    Unit* u;
    u8 v1;
    MapThing* r;
    s8 b1;
    s8 b0;
    ItemData* x;
    u8 v2;
#if TARGET_PC
    menuRowItemBattlePrepare(a, b, c);
#else
    menuRowItemBattlePrepare();
#endif
    r = mapObjFindAt(lbl_803CB770, lbl_803CA870.x11, lbl_803CA870.y12, 7);
    x = itemRecordById(r->b4);
    u = lbl_803CA870.unit;
    b1 = r->b1;
    b0 = r->b0;
    v1 = itemMaxRangeWithSkill(x, u);
    v2 = itemMinRangeBase(x, u);
    mapRangeFillFrom(lbl_803EC898, b0, b1, v2, v1);
    mapRangeClipToSide(lbl_803EC898, r->b0, r->b1, r->b3);
    moveLimitViewStart();
    return 0;
}

extern "C" void ballistaListItemSlot(void) {
    sharedItemSlotInit(mapObjFindAt(lbl_803CB770, lbl_803CA870.unit->x102, lbl_803CA870.unit->y103, 7));
}

extern "C" int ballistaListRowSelect(void* a, void* b, MenuEntry* c) {
    if (c->active == 2) {
        return 0x10;
    }
    return 5;
}

extern "C" int ballistaListRowStateZero(void) {
    mapObjFindAt(lbl_803CB770, lbl_803CA870.unit->x102, lbl_803CA870.unit->y103, 7);
    return 0;
}

extern "C" int attackWeaponListOverlayStop(void) {
    moveLimitViewStop();
    return 0x0;
}

extern "C" int attackWeaponListOverlayStart(void* a, void* b, MenuEntry* c) {
    Unit* u;
    u8 v2;
    u8 v1;
#if TARGET_PC
    menuRowItemBattlePrepare(a, b, c);
#else
    menuRowItemBattlePrepare();
#endif
    if (c->active) {
        return 0;
    }
    u = lbl_803CA870.unit;
    {
        ItemSlot* s = &u->items[c->index];
        v2 = itemStatA(s->data, u);
        v1 = itemStatB(s->data, u);
    }
    mapPlaneFill(lbl_803EC898, 6, -1);
    mapPlaneFill(lbl_803EC898, 9, 0);
    mapPlaneSelect(lbl_803EC898, 7);
    mapRangeFillFrom(lbl_803EC898, u->x102, u->y103, v2, v1);
    moveLimitViewStart();
    return 0;
}

extern "C" int attackWeaponListRowSelect(void* a, void* b, MenuEntry* c) {
    if (c->active == 2) {
        return 0x10;
    }
    unitEquipItem(lbl_803CA870.unit, c->index);
    return 5;
}

extern "C" int attackWeaponListRowState(void* a, void* b, u32 idx) {
    ItemSlot* s = &lbl_803CA870.unit->items[idx];
    if (s == 0 || s->data == 0) {
        return 3;
    }
    if ((itemSlotAttrsPtr(s)->flags4 & 0x11) == 0) {
        return 3;
    }
    if (unitCanUseWeaponItem(lbl_803CA870.unit, s->data) == 0) {
        return 2;
    }
    if (lbl_803CA870.b0c == 0x28) {
        weaponRangeTilesVisit(lbl_803CA870.unit, s->data);
    } else {
        weaponRangeUnitsVisit(lbl_803CA870.unit, s->data);
    }
    if (lbl_803E7320.i0 == 0) {
        return 2;
    }
    return 1;
}

extern "C" int menuSelectDirect(void* a, void* b) {
    actionStateSet(&lbl_803CA870, 0x34);
    ordersMenuOpen(b);
    return 4;
}

extern "C" void menuTintDirect(void) {
    Bytes4 v = *textColourGet(6);
    gfxSetColourPacked(&v);
}

extern "C" int menuIsActiveDirect(void) {
    if ((gameDataSettingsPtr(&lbl_803CAB38)->w0 & 3) == 2) {
        return 3;
    }
    if (skillTableHasName(lbl_803CA870.unit->x12c, lbl_804CA4D8) == 0) {
        return 3;
    }
    if (unitLinkChainLength((u8*)lbl_804CB814 + 0x24) == 0) {
        return 3;
    }
    if (gameDataChapterNotMainStory(&lbl_803CAB38) == 0) {
        return 3;
    }
    if (flagExists(&lbl_803CAB38, lbl_8037D3A0)) {
        return 3;
    }
    return 0;
}

extern "C" const char* menuHelpDirect(void) {
    return messageTextResolve(lbl_8037D394);
}

extern "C" const char* menuCaptionDirect(void) {
    return messageTextResolve(lbl_8037D388);
}

extern "C" int menuSelectOrder(void* a, void* b) {
    actionStateSet(&lbl_803CA870, 0x33);
    ordersMenuOpen(b);
    return 4;
}

extern "C" void menuTintOrder(void) {
    Bytes4 v = *textColourGet(7);
    gfxSetColourPacked(&v);
}

extern "C" int menuIsActiveOrder(void) {
    if ((gameDataSettingsPtr(&lbl_803CAB38)->w0 & 3) == 2) {
        return 3;
    }
    if (skillTableHasName(lbl_803CA870.unit->x12c, lbl_804CA4D8) == 0) {
        return 3;
    }
    if (unitLinkChainLength(lbl_804CB814) <= 1) {
        return 3;
    }
    if (gameDataChapterNotMainStory(&lbl_803CAB38) == 0) {
        return 3;
    }
    if (flagExists(&lbl_803CAB38, lbl_8037D3C4)) {
        return 3;
    }
    return 0;
}

extern "C" const char* menuHelpOrder(void) {
    return messageTextResolve(lbl_8037D3B8);
}

extern "C" const char* menuCaptionOrder(void) {
    return messageTextResolve(lbl_8037D3AC);
}

extern "C" int menuSelectRockFall(void) {
    actionStateSet(&lbl_803CA870, 0x2f);
    return 0x5;
}

extern "C" int menuIsActiveRockFall(void) {
    if (lbl_803CA870.b16) {
        return 3;
    }
    if (unitHasShoveSkill(lbl_803CA870.unit) == 0) {
        return 3;
    }
    return mapObjFindAt(lbl_803CB770, lbl_803CA870.x11, lbl_803CA870.y12, 10) ? 0 : 3;
}

extern "C" const char* menuHelpRockFall(void) {
    return messageTextResolve(lbl_804CA1F8);
}

extern "C" const char* menuCaptionRockFall(void) {
    return messageTextResolve(lbl_804CA1F0);
}

extern "C" int menuFlutterOverlayStop(void) {
    moveLimitViewStop();
    return 0x0;
}

extern "C" int menuFlutterOverlayStart(void) {
    flutterOverlayPrepareNop(lbl_803CA870.unit);
    moveLimitViewStart();
    return 0;
}

extern "C" int menuSelectFlutter(void* a, void* b, MenuEntry* c) {
    if (c->active) {
        return 0x10;
    }
    actionStateSet(&lbl_803CA870, 0x1e);
    return 5;
}

extern "C" int menuIsActiveFlutter(void) {
    return 0x3;
}

extern "C" const char* menuHelpFlutter(void) {
    return messageTextResolve(lbl_804CA200);
}

extern "C" const char* menuCaptionFlutter(void) {
    return messageTextResolve(lbl_8037D3D0);
}

extern "C" int menuIsActiveDemetamor(void) {
    if (lbl_803CA870.b16) {
        return 3;
    }
    if (skillTableHasName(lbl_803CA870.unit->x12c, lbl_804CA4F0)) {
        return 3;
    }
    if (skillTableHasName(lbl_803CA870.unit->x12c, lbl_804CA4F4)) {
        return 3;
    }
    return skillTableHasName(lbl_803CA870.unit->x12c, lbl_804CA4EC) ? 0 : 3;
}

extern "C" int menuSelectDemetamor(void) {
    actionStateSet(&lbl_803CA870, 0x3f);
    return 0x5;
}

extern "C" const char* menuHelpDemetamor(void) {
    return messageTextResolve(lbl_8037D3EC);
}

extern "C" const char* menuCaptionDemetamor(void) {
    return messageTextResolve(lbl_8037D3DC);
}

extern "C" int menuIsActiveHumanMetamor(void) {
    if (lbl_803CA870.b16) {
        return 3;
    }
    if (skillTableHasName(lbl_803CA870.unit->x12c, lbl_804CA4EC)) {
        return 3;
    }
    if (skillTableHasName(lbl_803CA870.unit->x12c, lbl_804CA4F0)) {
        return 3;
    }
    if (skillTableHasName(lbl_803CA870.unit->x12c, lbl_804CA4F4)) {
        return 3;
    }
    return skillTableHasName(lbl_803CA870.unit->x12c, lbl_804CA650) ? 0 : 3;
}

extern "C" int menuSelectHumanMetamor(void) {
    actionStateSet(&lbl_803CA870, 0x3e);
    return 0x5;
}

extern "C" const char* menuHelpHumanMetamor(void) {
    return messageTextResolve(lbl_8037D40C);
}

extern "C" const char* menuCaptionHumanMetamor(void) {
    return messageTextResolve(lbl_8037D3FC);
}
