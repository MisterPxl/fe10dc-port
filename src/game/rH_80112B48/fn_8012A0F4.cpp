#include "game/names.h"
/* Inventory add with auto-equip, 8012A0F4 and 8012A440. */
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off

extern "C" {

struct Item {
    u8 pad0[0x38];
#if TARGET_PC   /* Wii-order words (fe10/endian.h fe10_wii_u64) */
    fe10_wii_u64 flags;    /* 0x38 */
#else
    u64 flags;    /* 0x38 */
#endif
};

extern int skillTableHasName(void*, void*);
extern u8* itemSlotAttrsPtr(Inv*);
extern void itemSlotAssign(Inv*, Inv*);
extern void itemSlotClearReturnSelf(Inv*);
extern void itemSlotDtor(Inv*, int);
extern void itemSlotClear(Inv*);
extern s8 unitEquippedWeaponIndex(Unit*);
extern void itemSlotInitByName(Inv*, void*);
extern int unitCanUseItem(Unit*, Item*);
extern int gameControllerWord60(void);
extern u8* itemUseEffectHandlerFind(Item*);
extern int itemUseEffectCanUse(Unit*, Item*);
extern void* lbl_804CA4EC;
extern void* lbl_804CA4FC;

static inline BOOL ItemT(Unit* u, Item* it, u64 f) {
    if (f & 4) {
        if (skillTableHasName(u->skills, lbl_804CA4FC)) {
            return 1;
        }
        if (skillTableHasName(u->skills, lbl_804CA4EC)) {
            return 1;
        }
        return 0;
    }
    if (u->wt == 0) {
        return 1;
    }
    if (f & 2) {
        return 0;
    }
    return !(f & 0x10);
}

#pragma push
#pragma use_lmw_stmw on

static inline BOOL ItemW1(Unit* u, Item* it, u64 f) {
    if (!(f & 1)) {
        return 0;
    }
    if (ItemT(u, it, f) == 0) {
        return 0;
    }
    return unitCanUseItem(u, it) != 0;
}

static inline BOOL ItemW2(Unit* u, Item* it, u64 f) {
    if (!(f & 0x10)) {
        return 0;
    }
    if (ItemT(u, it, f) == 0) {
        return 0;
    }
    return unitCanUseItem(u, it) != 0;
}

static inline BOOL ItemA40(Unit* u, Item* it, u64 f) {
    if (!(f & 0x40)) {
        return 0;
    }
    return unitCanUseItem(u, it);
}

static inline BOOL ItemA20(Item* it, u64 f) {
    if ((f & 0x20) == 0) {
        return 0;
    }
    return (f & 0x1000000000000ULL) == 0;
}

static inline BOOL ItemCanW(Unit* u, Item* it, u64 f) {
    if (f & 0x60) {
        return 0;
    }
    if (f & 1) {
        return ItemW1(u, it, f);
    }
    if (f & 0x10) {
        return ItemW2(u, it, f);
    }
    return 0;
}

static inline BOOL ItemCanA(Unit* u, Item* it, u64 f) {
    if (f & 0x11) {
        return 0;
    }
    if (f & 0x20) {
        return ItemA20(it, f);
    }
    if (f & 0x40) {
        return ItemA40(u, it, f);
    }
    return 0;
}

static inline BOOL ItemCanF(Unit* u, Item* it, u64 f) {
    if (f & 0x11) {
        return ItemCanW(u, it, f);
    }
    if (f & 0x60) {
        return ItemCanA(u, it, f);
    }
    return 0;
}


static inline int FreeSlot(Unit* u) {
    int i;
    for (i = 0; i < 7; i++) {
        if (u->inv[i].item == 0) {
            return i;
        }
    }
    return -1;
}


BOOL unitAddItemAndEquip(Unit* u, Inv* src) {
    Inv* e;
    Item* it;
    int k = FreeSlot(u);
    if (k < 0) {
        return 0;
    }
    e = &u->inv[k];
    itemSlotAssign(e, src);
    e->equipped = 0;
    if (e && e->item && (*(u32*)(itemSlotAttrsPtr(e) + 4) & 0x11) && unitEquippedWeaponIndex(u) < 0) {
        it = (Item*)e->item;
        if (ItemCanF(u, it, it->flags)) {
            e->equipped = 1;
        }
    }
    return 1;
}

BOOL unitAddItemByName(Unit* u, void* item) {
        BOOL r;
    Inv* e;
    Item* it;
    Inv t;
    int k;
        itemSlotClearReturnSelf(&t);
    itemSlotInitByName(&t, item);
    k = FreeSlot(u);
    if (k < 0) {
        r = 0;
    } else {
    e = &u->inv[k];
    itemSlotAssign(e, &t);
    e->equipped = 0;
    if (e && e->item && (*(u32*)(itemSlotAttrsPtr(e) + 4) & 0x11) && unitEquippedWeaponIndex(u) < 0) {
        it = (Item*)e->item;
        if (ItemCanF(u, it, it->flags)) {
            e->equipped = 1;
        }
    }
    r = 1;
    }
    itemSlotDtor(&t, -1);
    return r;
}
#pragma pop

}
