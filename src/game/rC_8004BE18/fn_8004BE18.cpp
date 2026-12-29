#include "game/names.h"
#include "game/rC_8004BE18/decls.h"
#pragma use_lmw_stmw on

extern "C" int dropSkillLineSlot44ReturnZero(void) {
    return 0;
}

extern "C" int dropSkillLineSlot30Select(MenuCmd* a, void* b, MenuEntry* c) {
    ItemRef* r;
    if (c->active) {
        return 0x10;
    }
    r = a->v5c(c);
    lbl_804CB3E8.data = r->data;
    lbl_804CB3E8.b4 = r->b4;
    lbl_804CB3E8.b5 = r->b5;
    menuNodeCreate(lbl_803CAB20, b, 0);
    return 4;
}

/* The Wii leaves the row index in r5 for v58 (dropSkillLineNthUsableSkillSlot reads it). */
extern "C" int dropSkillLineSlot28RowCheck(MenuCmd* a
#if TARGET_PC
                           , void* b, u32 idx
#endif
                           ) {
    ItemRef* r = a->v58(lbl_804CB3E0
#if TARGET_PC
                        , idx
#endif
                        );
    ItemData* d;
    if (r == 0 || (d = r->data) == 0) {
        return 3;
    }
    if (r->b5 & 1) {
        return 2;
    }
    if (lbl_804CB3E8.data != 0 && d->id1c == lbl_804CB3E8.data->id1c) {
        return 1;
    }
    return 0;
}

extern "C" ItemSlot* inventoryFullLineSlot4CItemSlotByRow(void* a, MenuEntry* c) {
    return getSlot(c->index);
}

extern "C" int inventoryFullLineSlot10ReturnZero(void) {
    return 0;
}

extern "C" int inventoryFullLineSlot44ReturnZero(void) {
    return 0;
}

extern "C" void inventoryFullLineCloseAndDrawInfo(MenuCmd* a, void* b, MenuEntry* c) {
    a->v50();
    itemRowDrawInfoPanel(getSlot(c->index), !c->active, c->x, c->y);
}

extern "C" int inventoryFullLineSelectRow(void* a, void* b, MenuEntry* c) {
    if (c->active) {
        return 0x10;
    }
    lbl_803CA870.itemIdx = c->index;
    menuNodeCreate(lbl_803CAB08, b, 0);
    return 4;
}

extern "C" int inventoryFullLineSlot28RowState(void* a, void* b, u32 idx) {
    if ((itemSlotAttrsPtr(getSlot(idx))->flags4 & 4) || isUnusableA(getSlot(idx))) {
        return 2;
    }
    if (!gameDataHasConvoy(&lbl_803CAB38) && isUnusableB(getSlot(idx))) {
        return 2;
    }
    if (idx == 7) {
        return 1;
    }
    return 0;
}

extern "C" int itemMenuSelectStoreRow(void* a, void* b, MenuEntry* c) {
    if (c->active) {
        return 0x10;
    }
    lbl_803CA870.i18 = c->index;
    return 5;
}

extern "C" void itemMenuStepCloseAndDraw(MenuCmd* a, Menu* b, MenuEntry* c) {
    a->v50();
    itemRowDrawInfoPanel(&b->owner->unit->items[c->index], !c->active, c->x, c->y);
}

extern "C" int itemMenuRowStateByFlags(void* a, void* b, u32 idx) {
    ItemSlot* s = &lbl_803CA870.unit2->items[idx];
    if (s->data == 0) {
        return 3;
    }
    return itemSlotRepairable(s) == 0 ? 2 : 0;
}

extern "C" void itemMenuStepCloseAndDrawAlt(MenuCmd* a, Menu* b, MenuEntry* c) {
    a->v50();
    itemRowDrawInfoPanel(&b->owner->unit->items[c->index], !c->active, c->x, c->y);
}
