#include "game/names.h"
/* Raise weapon ranks to what the equipped items need, 8011FC88. */
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off
extern "C" {
extern int skillTableHasName(void*, void*);
extern u8* itemSlotAttrsPtr(Inv*);
extern int unitItemUseGateWithPrecheck(Unit*, u8*);
extern s16 unitWeaponRankFor(Unit*, u8);
static inline u8 IT(u8* p) { return p ? p[0x12] : 0x13; }
static inline s16 IR(u8* p) { return p ? *(s16*)(p + 0x18) : 0; }
void unitRaiseWeaponRanksFromItems(Unit* u) {
    Inv* e;
    int i;
    e = u->inv;
    for (i = 0; i < 7; i++) {
        if (e == 0 || e->item == 0) break;
        if ((*(u32*)(itemSlotAttrsPtr(e) + 4) & 0x11) && unitItemUseGateWithPrecheck(u, e->item) == 0) {
            if (IT(e->item) < 0xc) {
              if (unitWeaponRankFor(u, IT(e->item)) != 0) {
                s16 a = IR(e->item);
                if (unitWeaponRankFor(u, IT(e->item)) < a) {
                    u->s2D4[IT(e->item)] = IR(e->item);
                }
              }
            }
        }
        e++;
    }
}
}
