#include "game/names.h"
#include "game/rE_800E5DE4/types.h"
#pragma auto_inline off

#if TARGET_PC
typedef struct SlotEnt {
    FE10_P32(void) key;
    u8 pad4[0x24];
} SlotEnt;
#else
typedef struct SlotEnt {
    void* key;
    u8 pad4[0x24];
} SlotEnt;
#endif
#if TARGET_PC
typedef struct SlotTbl {
    s32 count;
    FE10_P32(SlotEnt) ents;
} SlotTbl;
#else
typedef struct SlotTbl {
    s32 count;
    SlotEnt* ents;
} SlotTbl;
#endif
#if TARGET_PC
typedef struct Item { u8 pad[5]; u8 fl2 : 7; u8 fl : 1; u8 pad6[0x22]; } Item;  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
typedef struct Item { u8 pad[5]; u8 fl : 1; u8 fl2 : 7; u8 pad6[0x22]; } Item;
#endif

extern "C" {
extern void itemSlotClear(SlotEnt*);
extern int itemSlotWorth(SlotEnt*);
extern void itemSlotAssign(SlotEnt*, Item*);
extern void itemSlotClearReturnSelf(Item*);
extern void itemSlotInitByName(Item*, void*);
extern void itemSlotDtor(Item*, int);

static inline int FreeSlot(SlotTbl* t) {
    int i;
    for (i = 0; i < t->count; i++) {
        if (t->ents[i].key == NULL) {
            return i;
        }
    }
    return -1;
}
static inline int Oldest(SlotTbl* t) {
    int m = 999999;
    int best = -1;
    int i;
    for (i = 0; i < t->count; i++) {
        if (t->ents[i].key) {
            int k = itemSlotWorth(&t->ents[i]);
            if (m > k) {
                m = k;
                best = i;
            }
        }
    }
    return best;
}
static inline int Add(SlotTbl* t, Item* it) {
    int i;
    it->fl = 0;
    i = FreeSlot(t);
    if (i < 0) return 0;
    itemSlotAssign(&t->ents[i], it);
    return 1;
}
#pragma use_lmw_stmw on
void itemListStoreDiscardingCheapest(SlotTbl* t, Item* it) {
    if (!Add(t, it)) {
        itemSlotClear(&t->ents[Oldest(t)]);
        Add(t, it);
    }
}
void itemListStoreByNameDiscardingCheapest(SlotTbl* t, void* a) {
    Item x;
    int r;
    itemSlotClearReturnSelf(&x);
    itemSlotInitByName(&x, a);
    r = Add(t, &x);
    itemSlotDtor(&x, -1);
    if (!r) {
        Item y;
        itemSlotClear(&t->ents[Oldest(t)]);
        itemSlotClearReturnSelf(&y);
        itemSlotInitByName(&y, a);
        Add(t, &y);
        itemSlotDtor(&y, -1);
    }
}
#pragma use_lmw_stmw off
}
