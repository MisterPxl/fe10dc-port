#include "game/names.h"
/* Unit inventory management, 8012A7B8..8012AD38. */
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off

extern "C" {

extern int skillTableHasName(void*, void*);
extern int itemSlotConsumeUse(Inv*);
extern void itemSlotClear(Inv*);
extern void itemSlotClearReturnSelf(Inv*);
extern void itemSlotDtor(Inv*, int);
extern void itemSlotAssign(Inv*, Inv*);
extern u8* itemSlotAttrsPtr(Inv*);
extern int itemSlotWorth(Inv*);
extern void unitEquipWeapon(Unit*, int);
extern void* lbl_804CA4EC;
extern void* lbl_804CA4FC;
void unitCompactItems(Unit* u);

BOOL unitConsumeItemUse(Unit* u, int i) {
    if (itemSlotConsumeUse(&u->inv[i])) {
        unitCompactItems(u);
        return 1;
    }
    return 0;
}

void unitRemoveItemSlot(Unit* u, s8 i) {
    itemSlotClear(&u->inv[i]);
    unitCompactItems(u);
}

void unitClearDropMarks(Unit* u) {
    Inv* it = u->inv;
    int i;
    for (i = 0; i < 7; i++) {
        if (it && it->item) {
            it->bit40 = 0;
        }
        it++;
    }
}

void unitRemoveTemporaryItems(Unit* u) {
    Inv* it = u->inv;
    int i;
    for (i = 0; i < 7; i++) {
        if (it && it->item && it->bits2) {
            itemSlotClear(it);
        }
        it++;
    }
    unitCompactItems(u);
    unitEquipWeapon(u, -1);
}

BOOL unitInventoryIsFull(Unit* u) {
    u32 i;
    for (i = 0; i < 7; i++) {
        if (u->inv[i].item == 0) {
            break;
        }
    }
    if (i == 7) {
        return 1;
    }
    return 0;
}

static inline u32 InvA(Inv* it) {
    return *(u32*)itemSlotAttrsPtr(it) & 0x20000;
}

static inline u32 InvB(Inv* it) {
    return it->bit10;
}

#pragma push
#pragma use_lmw_stmw on
s8 unitCheapestDiscardableSlot(Unit* u) {
    Inv* it = u->inv;
    int idx = -1;
    int best = 1000000;
    int i;
    for (i = 0; i < 7; i++) {
        if (it && it->item) {
            BOOL t = InvA(it) || InvB(it);
            if (!t) {
                if (itemSlotWorth(it) < best) {
                    idx = i;
                    best = itemSlotWorth(it);
                }
            }
        }
        it++;
    }
    return idx;
}
#pragma pop

BOOL unitWeaponUsableByFlags(Unit* u, u8* w) {
    u32 f = *(u32*)(w + 0x3c);
    if (f & 4) {
        if (skillTableHasName(u->skills, lbl_804CA4FC)) {
            return 1;
        }
        return skillTableHasName(u->skills, lbl_804CA4EC);
    }
    if (u->wt == 0) {
        return 1;
    }
    if (f & 2) {
        return 0;
    }
    return !(f & 0x10);
}

}
