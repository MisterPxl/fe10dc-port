#include "game/names.h"
/* NOT MATCHING, not compiled. unitAddItemAndEquip (18 words), unitAddItemByName (33 words): only u and the item pointer are swapped (want u r29, item r30). */
/* Inventory add, item-usable checks, 80129B20, 8012A0F4..8012BA08. */
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off

extern "C" {

struct Item {
    u8 pad0[0x38];
    u64 flags;    /* 0x38 */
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

static inline BOOL InvAdd(Unit* u, Inv* src) {
    int k = FreeSlot(u);
    Inv* e;
    if (k < 0) {
        return 0;
    }
    e = &u->inv[k];
    itemSlotAssign(e, src);
    e->equipped = 0;
    if (e && e->item && (*(u32*)(itemSlotAttrsPtr(e) + 4) & 0x11) && unitEquippedWeaponIndex(u) < 0) {
        Item* it = (Item*)e->item;
        if (ItemCanF(u, it, it->flags)) {
            e->equipped = 1;
        }
    }
    return 1;
}

BOOL unitAddItemAndEquip(Unit* u, Inv* src) {
    return InvAdd(u, src);
}

BOOL unitAddItemByName(Unit* u, void* item) {
    BOOL r;
    Inv t;
    itemSlotClearReturnSelf(&t);
    itemSlotInitByName(&t, item);
    r = InvAdd(u, &t);
    itemSlotDtor(&t, -1);
    return r;
}


BOOL unitItemUseGateWithPrecheck(Unit* u, Item* it) {
    u64 f = it->flags;
    if (f & 0x20) {
        return 1;
    }
    return ItemCanF(u, it, f);
}

static inline BOOL ItemChk(Item* it, int k) {
    u8* p = itemUseEffectHandlerFind(it);
    if (p == 0) {
        return 0;
    }
#if TARGET_PC
    if (((void*)fe10_p32(*(u32*)(p))) == 0)
#else
    if (*(void**)p == 0)
#endif
    {
        return 0;
    }
    return p[k];
}

BOOL unitCanActOnItem(Unit* u, Item* it) {
    u64 f = it->flags;
    if (f & 0x20) {
        if (gameControllerWord60() == 0x13) {
            if (ItemChk(it, 4) == 0) {
                return 0;
            }
            return itemUseEffectCanUse(u, it);
        }
        if (ItemChk(it, 5) == 0) {
            return 0;
        }
        return itemUseEffectCanUse(u, it);
    }
    return ItemCanF(u, it, f);
}

BOOL unitItemUseGateOffensive(Unit* u, Item* it) {
    u64 f = it->flags;
    return ItemCanF(u, it, f);
}

BOOL unitCanUseWeaponFlagItem(Unit* u, Item* it) {
    u64 f = it->flags;
    return ItemCanW(u, it, f);
}

}
