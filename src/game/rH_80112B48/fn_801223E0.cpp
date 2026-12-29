#include "game/names.h"
/* Assign a unit to a side, 801223E0. */
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off
extern "C" {
extern int skillTableHasName(void*, void*);
extern u8* itemSlotAttrsPtr(Inv*);
extern void unitEffectiveTeam(void*, Unit*);
void unitSetArmyRecord(Unit* u, u8* t) {
    u->team = t;
    unitEffectiveTeam(u->u390, u);
    switch (t[8]) {
    case 0:
    case 5:
    case 8:
    case 9:
    case 10:
        u->flags108 |= 0x10;
    }
}
}
