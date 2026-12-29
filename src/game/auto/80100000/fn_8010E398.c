#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
s32 * gameDataSettingsPtr();
extern u8 lbl_803CAB38[0x988];

#if TARGET_PC
extern int fe10_everyone_hostile; /* fn_8010DB48.cpp */
#endif
s32 armyRelation(s8 *arg0, s8 *arg1) {
    u8 temp_r31;
    u8 temp_r30;

#if TARGET_PC
    if (fe10_everyone_hostile) return 1;
#endif
    temp_r31 = M2C_FIELD(arg1, u8 *, 8);
    temp_r30 = M2C_FIELD(arg0, u8 *, 8);
    if (temp_r30 == temp_r31) {
        return 0;
    }
    if ((u32) (*gameDataSettingsPtr(lbl_803CAB38) & 3) == 2) {
        return 1;
    }
    if ((temp_r30 == 1) || (temp_r31 == 1)) {
        return 1;
    }
    return 2;
}

