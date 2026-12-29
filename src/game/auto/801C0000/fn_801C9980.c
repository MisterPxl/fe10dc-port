#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void battleInitFromTableWithUnit(void *, void *, char);
FE10_PROTO void weaponSlotSetAndDispatch(void *, char);
FE10_PROTO unsigned char * selectedItemSlotAddress(char *);
FE10_PROTO void battleStaffExpAward(void *);
FE10_PROTO void itemApplyUseEffect(void *, void *, int);
#else
M2C_UNK battleInitFromTableWithUnit();
M2C_UNK weaponSlotSetAndDispatch();
s32 * selectedItemSlotAddress();
M2C_UNK battleStaffExpAward();
M2C_UNK itemApplyUseEffect();
#endif
extern u8 itemGoddessRodRestoreArmy[0xf0];
extern u8 lbl_803C8E80[0x1648];
extern u8 lbl_803CA870[0x130];

s32 itemUseGoddessRod(s32 arg0) {
#if TARGET_PC
    battleInitFromTableWithUnit(lbl_803C8E80, fe10_p32((u32)M2C_FIELD(lbl_803CA870, s32 *, 0)), -1);
#else
    battleInitFromTableWithUnit(lbl_803C8E80, M2C_FIELD(lbl_803CA870, s32 *, 0), -1);
#endif
    weaponSlotSetAndDispatch(lbl_803C8E80, (s8) M2C_FIELD(lbl_803CA870, u8 *, 0xE));
    battleStaffExpAward(lbl_803C8E80);
#if TARGET_PC
    itemApplyUseEffect(fe10_p32(*(u32*)selectedItemSlotAddress(lbl_803CA870)), fe10_i2p(arg0), (int)fe10_c32((const void*)itemGoddessRodRestoreArmy));  /* Wii address of the callback */
#else
    itemApplyUseEffect(*selectedItemSlotAddress(lbl_803CA870), arg0, itemGoddessRodRestoreArmy);
#endif
    return 0;
}
