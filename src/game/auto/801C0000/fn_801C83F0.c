#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void actionStateSet(char *, char);
FE10_PROTO void battleSetupWeaponSlotAndRun(int, int);
#else
M2C_UNK actionStateSet();
M2C_UNK battleSetupWeaponSlotAndRun();
#endif
extern u8 lbl_803CA870[0x130];

s32 itemUseCardActionEnter(s32 arg0) {
    battleSetupWeaponSlotAndRun(lbl_803CA870, arg0);
    actionStateSet(lbl_803CA870, 0x4F);
    return 1;
}
