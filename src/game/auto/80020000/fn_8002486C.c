#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void actionStateSet(char *, char, ...);
#else
M2C_UNK actionStateSet();
#endif
extern u8 lbl_803CA870[0x130];

s32 menuSelectReinforceFight(s32 arg0, s8 *arg1) {
    s8 *temp_r5;

#if TARGET_PC
    temp_r5 = ((s8 *)fe10_p32(M2C_FIELD(arg1, u32 *, 0x18)));
#else
    temp_r5 = M2C_FIELD(arg1, s8 **, 0x18);
#endif
    M2C_FIELD(temp_r5, s8 *, 0x54) = 1;
    actionStateSet(lbl_803CA870, 0x87, temp_r5);
    return 5;
}

