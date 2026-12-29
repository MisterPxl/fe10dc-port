#include "game/names.h"
/* Weapon rank step, 8012C398. */
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off
extern "C" {
extern int skillTableHasName(void*, void*);
extern u8* itemSlotAttrsPtr(Inv*);
extern s16 unitWeaponRankAdjust(Unit*, int, int);
extern s16 weaponExpNextRankThreshold(int);
extern s16 weaponExpToRankFloor(int);
BOOL unitRaiseWeaponRank(Unit* u, u8 i) {
    s16 old = unitWeaponRankAdjust(u, i, ((const Unit*)u)->s2D4[i]);
    s16 now; {s16 t=weaponExpNextRankThreshold(old); now=unitWeaponRankAdjust(u,i,t);}
    u->s2D4[i] = now;
    old = weaponExpToRankFloor(old); now = weaponExpToRankFloor(now); return old != now;
}
}
