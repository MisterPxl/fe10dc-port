#include "game/names.h"
/* Skill scroll: give the unit the pending skill item (names guessed). */
#include "game/rT_80026898/types.h"
extern "C" {
extern Unit* lbl_804CB3E0;
#if TARGET_PC
extern FE10_P32(void) lbl_804CB3E8; /* 32-bit slot; the item bytes b4/b5 follow at +4 */
#else
extern void* lbl_804CB3E8;
#endif
void skillTableRemoveKey(void*, void*);
void* skillGetItem(void*);
void itemSlotClearReturnSelf(Item*);
void itemSlotInit(Item*, void*);
void itemSlotCopyFull(Item*, Item*);
void itemSlotDtor(Item*, int);
void unitItemAddWithFlags(Unit*, Slot*, void*);
static inline void* skl() { return skillGetItem(lbl_804CB3E8); }
void skillEditRemoveSkill(void* proc) {
    Item a;
    Item b;
    void* d;
    Unit* u = lbl_804CB3E0;
    skillTableRemoveKey(u->x12c, lbl_804CB3E8);
    d = skl();
    if (d) {
        itemSlotClearReturnSelf(&a);
        itemSlotInit(&a, d);
        itemSlotCopyFull(&b, &a);
        unitItemAddWithFlags(u, (Slot*)&b, proc);
        itemSlotDtor(&b, -1);
        itemSlotDtor(&a, -1);
    }
}
}
