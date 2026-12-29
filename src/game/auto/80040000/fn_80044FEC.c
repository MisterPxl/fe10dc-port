#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO int unitStatusBlocksAttack(void *);
FE10_PROTO int fe10_enraged(void *); /* fn_8010889C.cpp */
FE10_PROTO int armyRelationById(unsigned int, unsigned int);
#else
s32 unitStatusBlocksAttack();
u8 armyRelationById();
#endif
extern u8 lbl_803CAB38[0x988];

s32 unitSelectableByCursor(s8 *arg0) {
    s32 var_r3;
    u8 temp_r30;

    if (arg0 == NULL) {
        return 0;
    }
    if (unitStatusBlocksAttack(arg0 + 0x110) != 0) {
        return 1;
    }
#if TARGET_PC
    if (fe10_enraged(arg0 + 0x110)) { /* acts alone when the phase ends */
        return 1;
    }
#endif
#if TARGET_PC
    temp_r30 = M2C_FIELD(((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0xF4))), u8 *, 8);
#else
    temp_r30 = M2C_FIELD(M2C_FIELD(arg0, s8 **, 0xF4), u8 *, 8);
#endif
    if (armyRelationById(temp_r30, M2C_FIELD(lbl_803CAB38, u8 *, 0x11)) == 1) {
        return 2;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10C) & 1) {
        return 5;
    }
    var_r3 = 3;
    if (temp_r30 == (u8) M2C_FIELD(lbl_803CAB38, u8 *, 0x11)) {
        var_r3 = 6;
    }
    return var_r3;
}
