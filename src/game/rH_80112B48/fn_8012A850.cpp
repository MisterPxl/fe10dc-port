#include "game/names.h"
/* Compact the inventory, 8012A850. */
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off
extern "C" {
extern int skillTableHasName(void*, void*);
extern u8* itemSlotAttrsPtr(Inv*);
extern void itemSlotClearReturnSelf(Inv*);
extern void itemSlotDtor(Inv*, int);
extern void itemSlotAssign(Inv*, Inv*);
extern void itemSlotClear(Inv*);
void unitCompactItems(Unit* u) {
    Inv* s;
    Inv* it;
    int n;
    int i;
    int j;
    Inv t[7];
    itemSlotClearReturnSelf(&t[0]);
    itemSlotClearReturnSelf(&t[1]);
    itemSlotClearReturnSelf(&t[2]);
    itemSlotClearReturnSelf(&t[3]);
    itemSlotClearReturnSelf(&t[4]);
    itemSlotClearReturnSelf(&t[5]);
    itemSlotClearReturnSelf(&t[6]);
    it = u->inv;
    i = 0;
    n = 0;
    for (; i < 7; i++) {
        if (it->item) {
            itemSlotAssign(&t[n++], it);
            itemSlotClear(it);
        }
        it++;
    }
    s = t;
    for (j = 0; j < 7; j++) {
        if (s->item == 0) break;
        itemSlotAttrsPtr(s);
        itemSlotAssign(&u->inv[(u8)j], s);
        s++;
    }
    itemSlotDtor(&t[6], -1);
    itemSlotDtor(&t[5], -1);
    itemSlotDtor(&t[4], -1);
    itemSlotDtor(&t[3], -1);
    itemSlotDtor(&t[2], -1);
    itemSlotDtor(&t[1], -1);
    itemSlotDtor(&t[0], -1);
}
}
