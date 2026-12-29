#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void statUpNoticeShow(void *, void *, ...);
FE10_PROTO unsigned char * selectedItemSlotAddress(char *);
FE10_PROTO void unitAddWeightAndMovementBonus(void *, int, int);
FE10_PROTO int unitConsumeItemUse(void *, int);
#else
M2C_UNK statUpNoticeShow();
s8 ** selectedItemSlotAddress();
M2C_UNK unitAddWeightAndMovementBonus();
M2C_UNK unitConsumeItemUse();
#endif
extern u8 lbl_803C8E80[0x1648];
struct S870 { s32 a; u8 pad[10]; s8 b; u8 pad2[0x121]; };
extern struct S870 lbl_803CA870;

s32 itemUseBonusBooster(s32 arg0) {
    s32 temp_r30;
    s8 *temp_r29;

    temp_r30 = lbl_803CA870.a;
#if TARGET_PC   /* the item slot's data pointer is a 32-bit word */
    temp_r29 = fe10_p32(*(u32*)selectedItemSlotAddress(&lbl_803CA870));
#else
    temp_r29 = *selectedItemSlotAddress(&lbl_803CA870);
#endif
#if TARGET_PC
    unitAddWeightAndMovementBonus(fe10_i2p(temp_r30), (s8) M2C_FIELD(temp_r29, u8 *, 0x2B), (s8) M2C_FIELD(temp_r29, u8 *, 0x2A));
#else
    unitAddWeightAndMovementBonus(temp_r30, (s8) M2C_FIELD(temp_r29, u8 *, 0x2B), (s8) M2C_FIELD(temp_r29, u8 *, 0x2A));
#endif
#if TARGET_PC
    unitConsumeItemUse(fe10_i2p(temp_r30), lbl_803CA870.b);
#else
    unitConsumeItemUse(temp_r30, lbl_803CA870.b);
#endif
    M2C_FIELD(lbl_803C8E80, s32 *, 0x15EC) = (s32) (M2C_FIELD(lbl_803C8E80, s32 *, 0x15EC) | 0x2000);
#if TARGET_PC
    statUpNoticeShow(temp_r29, fe10_i2p(arg0), lbl_803C8E80);
#else
    statUpNoticeShow(temp_r29, arg0, lbl_803C8E80);
#endif
    return 1;
}

