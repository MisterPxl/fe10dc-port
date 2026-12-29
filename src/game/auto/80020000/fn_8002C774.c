#include "game/names.h"
#include "game/auto/m2c_prelude.h"
s32 * battleUnitWeaponSlotPtr();
#if TARGET_PC
FE10_PROTO int unitStatusBlocksAttack(void *);
#else
s32 unitStatusBlocksAttack();
#endif
s8 * itemSlotAttrsPtr(s32 *);
#if TARGET_PC   /* script mods (port/mods): fe10.battle on_strikes / on_follow_up, forecast side */
FE10_PROTO s32 fe10_scripts_strikes(void *, void *, void *, s32, s32);
FE10_PROTO s32 fe10_scripts_follow_up(void *, void *, void *, s32, s32);
#endif

s32 battleBlowCountForSide(s8 *arg0, s8 *arg1, s8 *arg2) {
    s32 temp_r3;
    s32 temp_r3_2;
    s32 var_r31;

    if ((s32) *battleUnitWeaponSlotPtr(arg1) == 0) {
        return 0;
    }
    temp_r3 = M2C_FIELD(arg1, s32 *, 0x3F0);
#if TARGET_PC
    if ((temp_r3 != 0) && (unitStatusBlocksAttack(fe10_i2p(temp_r3 + 0x110)) != 0)) {
#else
    if ((temp_r3 != 0) && (unitStatusBlocksAttack(temp_r3 + 0x110) != 0)) {
#endif
        return 0;
    }
    var_r31 = 1;
    if (M2C_FIELD(itemSlotAttrsPtr(battleUnitWeaponSlotPtr(arg1)), s32 *, 4) & 0x100) {
        var_r31 = 2;
    }
    temp_r3_2 = M2C_FIELD(arg0, s32 *, 0x15EC);
#if TARGET_PC
    var_r31 = fe10_scripts_strikes(arg0, arg1, arg2, var_r31, 1);
#endif
    if (
#if TARGET_PC
        fe10_scripts_follow_up(arg0, arg1, arg2, !(temp_r3_2 & 0x200) && !(temp_r3_2 & 0x8000) && ((s16) M2C_FIELD(arg1, s16 *, 0x44C) >= (s32) (M2C_FIELD(arg2, s16 *, 0x44C) + 4)), 1)
#else
        !(temp_r3_2 & 0x200) && !(temp_r3_2 & 0x8000) && ((s16) M2C_FIELD(arg1, s16 *, 0x44C) >= (s32) (M2C_FIELD(arg2, s16 *, 0x44C) + 4))
#endif
        ) {
        var_r31 *= 2;
    }
    return var_r31;
}
