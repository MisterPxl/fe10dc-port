#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void battleInitFromTableWithUnit(void *, void *, char);
FE10_PROTO void weaponSlotSetAndDispatch(void *, char);
FE10_PROTO void battleStaffExpAward(void *);
FE10_PROTO void recoveryEffect(char, char, void *);
#else
M2C_UNK battleInitFromTableWithUnit();
M2C_UNK weaponSlotSetAndDispatch();
M2C_UNK battleStaffExpAward();
M2C_UNK recoveryEffect();
#endif
extern u8 lbl_803C8E80[0x1648];
struct S870 { s32 a; s32 b; u8 pad[6]; u8 c; u8 pad1[4]; s8 d; s8 e; u8 pad2[0x11a]; };
extern struct S870 lbl_803CA870;

s32 itemUseUnlock(s32 arg0) {
#if TARGET_PC
    battleInitFromTableWithUnit(lbl_803C8E80, fe10_i2p(lbl_803CA870.a), -1);
#else
    battleInitFromTableWithUnit(lbl_803C8E80, lbl_803CA870.a, -1);
#endif
    weaponSlotSetAndDispatch(lbl_803C8E80, (s8) lbl_803CA870.c);
    battleStaffExpAward(lbl_803C8E80);
#if TARGET_PC
    recoveryEffect(lbl_803CA870.d, lbl_803CA870.e, fe10_i2p(arg0));
#else
    recoveryEffect(lbl_803CA870.d, lbl_803CA870.e, arg0);
#endif
    return 1;
}

