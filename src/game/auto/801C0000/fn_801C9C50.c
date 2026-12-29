#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void actionStateSet(char *, char);
FE10_PROTO int kind5NodeSpawn(void *, int, int, int);
#else
M2C_UNK actionStateSet();
M2C_UNK kind5NodeSpawn();
#endif
extern u8 lbl_803CA870[0x130];

s32 itemUnlockApply(s32 arg0) {
    u8 temp_r30;

    temp_r30 = M2C_FIELD(lbl_803CA870, u8 *, 0xC);
    actionStateSet(lbl_803CA870, 0U);
#if TARGET_PC
    kind5NodeSpawn(fe10_i2p(arg0), M2C_FIELD(lbl_803CA870, u8 *, 0xC), (s8) M2C_FIELD(lbl_803CA870, u8 *, 0x13), (s8) M2C_FIELD(lbl_803CA870, u8 *, 0x14));
#else
    kind5NodeSpawn(arg0, M2C_FIELD(lbl_803CA870, u8 *, 0xC), (s8) M2C_FIELD(lbl_803CA870, u8 *, 0x13), (s8) M2C_FIELD(lbl_803CA870, u8 *, 0x14));
#endif
    actionStateSet(lbl_803CA870, temp_r30);
    return 1;
}
