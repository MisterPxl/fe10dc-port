#include "game/names.h"
/* EQUIVALENT (regs, round 19b): tradeSwapStep: swaps the two chosen items of the item exchange screen, closes the gaps in both columns, recomputes which slots can be picked and moves the cursor to the nearest usable slot. */
#pragma use_lmw_stmw on
extern "C" {
typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned int u32;
typedef int BOOL;
struct F { u32 f0; u32 flags; };
#if TARGET_PC
struct Item { FE10_P32(void) p; u8 b4; u8 b5 : 7; u8 mark : 1; u8 rest[0x22]; };  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
struct Item { void* p; u8 b4; u8 mark : 1; u8 b5 : 7; u8 rest[0x22]; };
#endif
struct Slot { s16 x, y; Item item; u8 enabled, pad[3]; };
#if TARGET_PC
struct O {
    u8 pad[0x28]; s16 state; u8 p2a[6]; FE10_P32(void) a; FE10_P32(void) b; s16 x38, x3a;
    s8 side, index, oldSide, oldIndex; u8 flag, phase, x42, mode, filter, x45, p46[2]; FE10_P32(void) child;
};
#else
struct O {
    u8 pad[0x28]; s16 state; u8 p2a[6]; void* a; void* b; s16 x38, x3a;
    s8 side, index, oldSide, oldIndex; u8 flag, phase, x42, mode, filter, x45, p46[2]; void* child;
};
#endif
extern Slot lbl_803CB4D0[2][7];
void itemSlotClearReturnSelf(Item*);
void itemSlotDtor(Item*, int);
void itemSlotAssign(Item*, Item*);
void itemSlotClear(Item*);
F* itemSlotAttrsPtr(Item*);

/* Item with its constructor and destructor (itemSlotClearReturnSelf / itemSlotDtor) as a local object. */
struct ItemL : Item {
    ItemL() { itemSlotClearReturnSelf(this); }
    ~ItemL() { itemSlotDtor(this, -1); }
};

static inline void compact(int row) {
    ItemL t[7];
    Item* q;
    Slot* p;
    int i, n, k;
    for (i = 0, q = t; i < 7; i++, q++) {
        itemSlotClear(q);
    }
    n = 0;
    for (i = 0; i < 7; i++) {
        if (lbl_803CB4D0[row][i].item.p) {
            itemSlotAssign(&t[n++], &lbl_803CB4D0[row][i].item);
        }
        itemSlotClear(&lbl_803CB4D0[row][i].item);
    }
    for (k = 0, q = t, p = lbl_803CB4D0[row]; k < n; q++, p++, k++) {
        itemSlotAssign(&p->item, q);
    }
}

void tradeSwapStep(O* o) {
    Slot* row;
    Slot* p;
    int i, j, v;
    o->mode = 1;
    lbl_803CB4D0[o->side][o->index].item.mark = 0;
    lbl_803CB4D0[o->oldSide][o->oldIndex].item.mark = 0;
    ItemL tmp;
    itemSlotAssign(&tmp, &lbl_803CB4D0[o->side][o->index].item);
    itemSlotAssign(&lbl_803CB4D0[o->side][o->index].item, &lbl_803CB4D0[o->oldSide][o->oldIndex].item);
    itemSlotAssign(&lbl_803CB4D0[o->oldSide][o->oldIndex].item, &tmp);
    compact(0);
    compact(1);
    for (i = 0, row = lbl_803CB4D0[0]; i < 2; i++, row += 7) {
        for (j = 0, p = row; j < 7; j++, p++) {
            if (o->filter) {
                v = 0;
                if (p->item.p) {
                    if (itemSlotAttrsPtr(&p->item)->flags & 0x60) v = 1;
                }
                p->enabled = v;
            } else {
                p->enabled = p->item.p != 0;
            }
        }
    }
    {
        s8 side = o->oldSide;
        int k = o->oldIndex;
        Slot* s = &lbl_803CB4D0[side][k];
        for (;; s--, k--) {
            if (k < 0) break;
            if (s->enabled) break;
        }
        if (k >= 0) {
            o->side = side;
            o->index = k;
        }
    }
}
}
