#include "game/names.h"
#include "game/rE_800E5DE4/types.h"

/* Fixed table of 0x28-byte slots: +0 count, +4 entries; a slot is free when
 * its first word is NULL (guessed). */
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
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

#if TARGET_PC   /* Wii layout (convoy tables, rI shopItemOwnedCheck Tb view) */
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

typedef struct GameCfg {
    u8 pad0[0x8A];
    u8 unk8A; /* 0x8A */
} GameCfg;

extern void itemSlotClear(SlotEnt*);
extern u8 lbl_803CAB38[];
extern void* lbl_803856A0[];
extern GameCfg* gameDataCurrentChapterRecord(void*);

void itemListSlotNop(void) {
}

int itemListOccupiedCount(SlotTbl* t) {
    int n = 0;
    int i;
    for (i = 0; i < t->count; i++) {
        if (t->ents[i].key) {
            n++;
        }
    }
    return n;
}

int itemListFirstEmptySlot(SlotTbl* t) {
    int i;
    for (i = 0; i < t->count; i++) {
        if (t->ents[i].key == NULL) {
            return i;
        }
    }
    return -1;
}

int itemListFindItem(SlotTbl* t, void* key) {
    int i;
    for (i = 0; i < t->count; i++) {
        if (t->ents[i].key == key) {
            return i;
        }
    }
    return -1;
}

void itemListClearAt(SlotTbl* t, int i) {
    itemSlotClear(&t->ents[i]);
}

void* convoyListForArmy(u8 i) {
    return lbl_803856A0[i];
}

void* convoyListForCurrentArmy(void) {
    return lbl_803856A0[gameDataCurrentChapterRecord(lbl_803CAB38)->unk8A];
}
