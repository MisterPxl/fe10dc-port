#include "game/names.h"
#include "game/rC_8004BE18/decls.h"
#pragma use_lmw_stmw on

extern "C" int itemMenuRowStateForUnit(void* a, void* b, u32 idx) {
    ItemSlot* s = &lbl_803CA870.unit2->items[idx];
    if (s->data == 0) {
        return 3;
    }
    return unitCanStealItem(lbl_803CA870.unit, s) == 0 ? 2 : 0;
}

extern "C" int askNoSelectReturn9(void) {
    return 9;
}

extern "C" int askNoSlot28ReturnOne(void) {
    return 1;
}

extern "C" const char* askNoCaption(void) {
    return messageTextResolve(lbl_804CA160);
}

extern "C" int askNoSelectAlt(void) {
    actionStateSet(&lbl_803CA870, 0);
    return 9;
}

extern "C" int askNoAltSlot28ReturnOne(void) {
    return 1;
}

extern "C" const char* askNoCaptionAlt(void) {
    return messageTextResolve(lbl_804CA168);
}

extern "C" int askYesSelectReturn6(void) {
    return 6;
}

extern "C" int askYesSlot28ReturnZero(void) {
    return 0;
}

extern "C" const char* askYesCaption(void) {
    return messageTextResolve(lbl_804CA170);
}

extern "C" int discardAskNoSelect(void) {
    soundSfxStart(lbl_8037D2F0, 0.0f);
    return 1;
}

extern "C" int discardAskNoSlot28ReturnOne(void) {
    return 1;
}

extern "C" const char* discardAskNoCaption(void) {
    return messageTextResolve(lbl_804CA1B8);
}

extern "C" int askYesSelectAlt(void* a, MenuProc* b) {
    int f = 0;
    if ((itemSlotAttrsPtr(selectedItemSlotAddress(&lbl_803CA870))->flags0 & 0x100) &&
        (lbl_803CA870.unit->flags10c & 0x800000)) {
        f = 1;
    }
    unitRemoveItemSlot(lbl_803CA870.unit, lbl_803CA870.itemIdx);
    if (unitInventoryIsEmpty(lbl_803CA870.unit)) {
        actionStateSet(&lbl_803CA870, 0);
        if (f) {
            spriteCreateActive(lbl_8037B348, menuNodeChainLastSameKind(b)->f18);
        }
        return 6;
    }
    menuNodeRebuildRows(b->f18->f18);
    nodeUnblock(b->f18);
    if (f) {
        spriteCreateActive(lbl_8037B348, b->f18);
    }
    return 5;
}

extern "C" int askYesAltSlot28ReturnZero(void) {
    return 0;
}

extern "C" const char* askYesCaptionAlt(void) {
    return messageTextResolve(lbl_804CA1C0);
}

extern "C" int itemListRowSelect(void* a, void* b, MenuEntry* c) {
    ProcXY* p;
    lbl_803CA870.itemIdx = c->index;
    unitRefreshTransformItemFlag(lbl_803CA870.unit);
    p = (ProcXY*)menuNodeCreate(lbl_804CB3B0, b, 0);
    p->x = 0x180;
    p->y = 0x46;
    return 4;
}

extern "C" int itemMenuRowStateCanAct(void* a, void* b, u32 idx) {
    ItemData* d = lbl_803CA870.unit->items[idx].data;
    if (d == 0) {
        return 3;
    }
    return unitCanActOnItem(lbl_803CA870.unit, d) == 0 ? 2 : 0;
}
