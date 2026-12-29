#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void battleInitFromTableWithUnit(void *, void *, char);
FE10_PROTO void weaponSlotSetAndDispatch(void *, char);
FE10_PROTO void battleStaffExpAward(void *);
FE10_PROTO void useSceneTorch(void *, void (*)(void *));
FE10_PROTO void unitLightStatusSet(void *, void *, unsigned char);
#else
M2C_UNK battleInitFromTableWithUnit();
M2C_UNK weaponSlotSetAndDispatch();
M2C_UNK battleStaffExpAward();
M2C_UNK useSceneTorch();
M2C_UNK unitLightStatusSet();
#endif
extern u8 lbl_803C8E80[0x1648];
extern u8 lbl_803CA870[0x130];

s32 itemUseTorchRun(s32 arg0) {
#if TARGET_PC
    battleInitFromTableWithUnit(lbl_803C8E80, fe10_p32((u32)M2C_FIELD(lbl_803CA870, s32 *, 0)), -1);
#else
    battleInitFromTableWithUnit(lbl_803C8E80, M2C_FIELD(lbl_803CA870, s32 *, 0), -1);
#endif
    weaponSlotSetAndDispatch(lbl_803C8E80, (s8) M2C_FIELD(lbl_803CA870, u8 *, 0xE));
    battleStaffExpAward(lbl_803C8E80);
    unitLightStatusSet(lbl_803C8E80 + 0x110, lbl_803C8E80, 4);
#if TARGET_PC
    useSceneTorch(fe10_i2p(arg0), 0);
#else
    useSceneTorch(arg0, 0);
#endif
    return 0;
}
