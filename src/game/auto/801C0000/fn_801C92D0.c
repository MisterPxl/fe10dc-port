#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void battleInitDuelFromTemplates(void *, void *, void *);
FE10_PROTO void weaponSlotSetAndDispatch(void *, char);
FE10_PROTO unsigned char * selectedItemSlotAddress(char *);
FE10_PROTO void battleStaffExpAward(void *);
FE10_PROTO void unitHolyWaterStatusSet(void *, void *, unsigned char);
FE10_PROTO void itemApplyUseEffect(void *, void *, int);
FE10_PROTO void fe10_raise(void *, int); /* fn_8010889C.cpp */
/* What a campaign's copy of this staff raises, 1 to 4, or 0 (port/editor/campaign_host.cpp). The value makes it a definition. */
FE10_PROTO int (*fe10_item_raises)(void *) = 0;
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
#if TARGET_PC
    {
        int kind = fe10_item_raises ? fe10_item_raises(fe10_p32(*(u32*)selectedItemSlotAddress(lbl_803CA870))) : 0;
        if (kind) fe10_raise(lbl_803C8E80 + 0x5B0, kind);
        else unitHolyWaterStatusSet(lbl_803C8E80 + 0x5B0, lbl_803C8E80 + 0x4A0, 7);
    }
#else
    unitHolyWaterStatusSet(lbl_803C8E80 + 0x5B0, lbl_803C8E80 + 0x4A0, 7);
#endif
    battleStaffExpAward(lbl_803C8E80);
#if TARGET_PC
    itemApplyUseEffect(fe10_p32(*(u32*)selectedItemSlotAddress(lbl_803CA870)), fe10_i2p(arg0), 0);
#else
    itemApplyUseEffect(*selectedItemSlotAddress(lbl_803CA870), arg0, 0);
#endif
    return 0;
}
