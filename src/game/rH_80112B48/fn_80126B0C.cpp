#include "game/names.h"
/* Level-up allowance, 80126B0C. */
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off
extern "C" {
extern int skillTableHasName(void*, void*);
extern u8* itemSlotAttrsPtr(Inv*);
extern u8* gameDataSettingsPtr(void*);
extern u8 lbl_803CAB38[];
static inline BOOL E(u8 v, u8 k) { return v == k; }
u8 unitGetExperience(Unit* u) {
    if (*(u32*)gameDataSettingsPtr(lbl_803CAB38) & 3) {
        return 0xff;
    }
    if ((u32)u->team[8] == 1 || (u32)u->team[8] == 2 || (u32)u->team[8] == 3) {
        return 0xff;
    }
    return u->ff;
}
}
