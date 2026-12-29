#include "game/names.h"
/* Item use by a staff or promotion item, 8011E120. */
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off
extern "C" {
extern int skillTableHasName(void*, void*);
extern u8* itemSlotAttrsPtr(Inv*);
#if TARGET_PC
extern FE10_PROTO int unitHasDropItem(ptr32<const void>);
extern FE10_PROTO struct Inv * unitEquippedWeaponSlot(Unit*);
#else
extern int unitHasDropItem(void*);
extern int unitEquippedWeaponSlot(Unit*);
#endif
extern void unitEquipWeapon(Unit*, int);
extern int unitInventoryIsFull(Unit*);
extern s8 unitCheapestDiscardableSlot(Unit*);
extern void unitRemoveItemSlot(Unit*, int);
extern void unitCompactItems(Unit*);
extern void itemSlotClearReturnSelf(Inv*);
extern void itemSlotDtor(Inv*, int);
extern void* spawnRecordItemName(void*, int);
extern void spawnRecordItemFlags(void*, int);
extern void* itemRecordByName(void*);
extern int unitItemUseGateOffensive(Unit*, void*);
extern void itemSlotInitByName(Inv*, void*);
extern void unitAddItemAndEquip(Unit*, Inv*);
extern void unitAnimModeRefresh(Unit*);
BOOL unitGiveTemporaryWeapon(Unit* u, void* x) {
    s8 k;
    int i;
    void* s;
    Inv t;
    if (unitHasDropItem(x) == 0) {
        return 0;
    }
    if (unitEquippedWeaponSlot(u)) {
        return 0;
    }
    unitEquipWeapon(u, -1);
    if (unitEquippedWeaponSlot(u)) {
        return 0;
    }
    if (unitInventoryIsFull(u)) {
        k = unitCheapestDiscardableSlot(u);
        if (k < 0) {
            return 0;
        }
        unitRemoveItemSlot(u, k);
    }
    unitCompactItems(u);
    itemSlotClearReturnSelf(&t);
    for (i = 0; i < 7; i++) {
        s = spawnRecordItemName(x, i);
        spawnRecordItemFlags(x, i);
        if (s && unitItemUseGateOffensive(u, itemRecordByName(s))) {
            itemSlotInitByName(&t, s);
            t.bits2 = 1;
            unitAddItemAndEquip(u, &t);
            break;
        }
    }
    unitEquipWeapon(u, -1);
    unitAnimModeRefresh(u);
    itemSlotDtor(&t, -1);
    return 1;
}
}
