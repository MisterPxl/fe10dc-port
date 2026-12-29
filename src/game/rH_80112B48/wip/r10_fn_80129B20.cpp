#include "game/names.h"
/* NOT MATCHING, not compiled. unitMoveItemToFront: 4 words: s wants r29, gets r28. */
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off
extern "C" {
extern int skillTableHasName(void*, void*);
extern u8* itemSlotAttrsPtr(Inv*);
extern s8 unitEquippedWeaponIndex(Unit*);
extern void itemSlotClearReturnSelf(Inv*);
extern void itemSlotDtor(Inv*, int);
extern void itemSlotAssign(Inv*, Inv*);
extern void itemSlotClear(Inv*);
#pragma use_lmw_stmw on
Inv* unitMoveItemToFront(Unit* u, s8 k) {
    /*P*/
    Inv* s;
    Inv* q;
    Inv* it;
    int off;
    Inv* r;
    int i;
    int j;
/*E*/
    Inv t[7];
    if (k < 0) k = unitEquippedWeaponIndex(u);
    if (k < 0) return 0;
    itemSlotClearReturnSelf(&t[0]);
    itemSlotClearReturnSelf(&t[1]);
    itemSlotClearReturnSelf(&t[2]);
    itemSlotClearReturnSelf(&t[3]);
    itemSlotClearReturnSelf(&t[4]);
    itemSlotClearReturnSelf(&t[5]);
    itemSlotClearReturnSelf(&t[6]);
    q = &u->inv[k];
    itemSlotAssign(&t[0], q);
    itemSlotClear(q);
    it = u->inv;
    i = 0;
    q = it;
    off = 1;
    for (; i < 7; i++) {
        if (q->item) {
            itemSlotAssign(&t[off++], q);
        }
        q++;
    }
    s = t;
    for (j = 0; j < 7; j++, s++, it++) {
        itemSlotAttrsPtr(s);
        itemSlotAssign(&u->inv[(u8)j], s);
        if (it->item && it->equipped) r = it;
        
    }
    itemSlotDtor(&t[6], -1);
    itemSlotDtor(&t[5], -1);
    itemSlotDtor(&t[4], -1);
    itemSlotDtor(&t[3], -1);
    itemSlotDtor(&t[2], -1);
    itemSlotDtor(&t[1], -1);
    itemSlotDtor(&t[0], -1);
    return r;
}
}
