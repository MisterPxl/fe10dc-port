#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void statUpNoticeShow(void *, void *, ...);
FE10_PROTO unsigned char * selectedItemSlotAddress(char *);
FE10_PROTO void unitAddStatBonuses(void *, char *);
FE10_PROTO int unitConsumeItemUse(void *, int);
#else
M2C_UNK statUpNoticeShow();
s32 * selectedItemSlotAddress();
M2C_UNK unitAddStatBonuses();
M2C_UNK unitConsumeItemUse();
#endif
extern u8 lbl_803C8E80[0x1648];
struct S870 { s32 a; u8 pad[10]; s8 b; u8 pad2[0x121]; };
extern struct S870 lbl_803CA870;

s32 itemUseStatBooster(s32 arg0) {
    s32 temp_r30;

#if TARGET_PC   /* first word of the item record: 32-bit item data pointer */
    temp_r30 = *(s32*)selectedItemSlotAddress((char*)&lbl_803CA870);
#else
    temp_r30 = *selectedItemSlotAddress(&lbl_803CA870);
#endif
#if TARGET_PC
    unitAddStatBonuses(fe10_i2p(lbl_803CA870.a), fe10_i2p(temp_r30 + 0x22));
#else
    unitAddStatBonuses(lbl_803CA870.a, temp_r30 + 0x22);
#endif
#if TARGET_PC
    unitConsumeItemUse(fe10_i2p(lbl_803CA870.a), lbl_803CA870.b);
#else
    unitConsumeItemUse(lbl_803CA870.a, lbl_803CA870.b);
#endif
    M2C_FIELD(lbl_803C8E80, s32 *, 0x15EC) = (s32) (M2C_FIELD(lbl_803C8E80, s32 *, 0x15EC) | 0x2000);
#if TARGET_PC
    statUpNoticeShow(fe10_i2p(temp_r30), fe10_i2p(arg0), lbl_803C8E80);
#else
    statUpNoticeShow(temp_r30, arg0, lbl_803C8E80);
#endif
    return 1;
}

