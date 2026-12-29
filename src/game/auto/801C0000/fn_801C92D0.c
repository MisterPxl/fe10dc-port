#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void battleInitDuelFromTemplates(void *, void *, void *);
FE10_PROTO void weaponSlotSetAndDispatch(void *, char);
FE10_PROTO unsigned char * selectedItemSlotAddress(char *);
FE10_PROTO void battleStaffExpAward(void *);
FE10_PROTO void unitHolyWaterStatusSet(void *, void *, unsigned char);
FE10_PROTO void itemApplyUseEffect(void *, void *, int);
#else
M2C_UNK battleInitDuelFromTemplates();
M2C_UNK weaponSlotSetAndDispatch();
s32 * selectedItemSlotAddress();
M2C_UNK battleStaffExpAward();
M2C_UNK unitHolyWaterStatusSet();
M2C_UNK itemApplyUseEffect();
#endif
extern u8 lbl_803C8E80[0x1648];
extern u8 lbl_803CA870[0x130];

s32 itemUseMShield(s32 arg0) {
#if TARGET_PC
    battleInitDuelFromTemplates(lbl_803C8E80, fe10_p32((u32)M2C_FIELD(lbl_803CA870, s32 *, 0)), fe10_p32((u32)M2C_FIELD(lbl_803CA870, s32 *, 4)));
#else
    battleInitDuelFromTemplates(lbl_803C8E80, M2C_FIELD(lbl_803CA870, s32 *, 0), M2C_FIELD(lbl_803CA870, s32 *, 4));
#endif
    weaponSlotSetAndDispatch(lbl_803C8E80, (s8) M2C_FIELD(lbl_803CA870, u8 *, 0xE));
    unitHolyWaterStatusSet(lbl_803C8E80 + 0x5B0, lbl_803C8E80 + 0x4A0, 7);
    battleStaffExpAward(lbl_803C8E80);
#if TARGET_PC
    itemApplyUseEffect(fe10_p32(*(u32*)selectedItemSlotAddress(lbl_803CA870)), fe10_i2p(arg0), 0);
#else
    itemApplyUseEffect(*selectedItemSlotAddress(lbl_803CA870), arg0, 0);
#endif
    return 0;
}
