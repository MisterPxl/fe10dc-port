#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
s32 sallyProcIsRunning();
#if TARGET_PC
FE10_PROTO int unitConsumeItemUse(void *, int);
FE10_PROTO void classChangeSpawnKind0(void *, void *);
FE10_PROTO void classChangeSpawnKind2(void *, void *);
FE10_PROTO void classChangeSpawnKind4(void *, void *);
#else
M2C_UNK unitConsumeItemUse();
M2C_UNK classChangeSpawnKind0();
M2C_UNK classChangeSpawnKind2();
M2C_UNK classChangeSpawnKind4();
#endif
s32 basesProcActiveCheck();
extern u8 lbl_803C8E80[0x1648];
extern u8 lbl_803CA870[0x130];

s32 itemUsePromote(s32 arg0) {
    s32 temp_r31;
    s32 a;

    temp_r31 = M2C_FIELD(lbl_803CA870, s32 *, 0);
#if TARGET_PC
    unitConsumeItemUse(fe10_i2p(temp_r31), a = M2C_FIELD(lbl_803CA870, s8 *, 0xE));
#else
    unitConsumeItemUse(temp_r31, a = M2C_FIELD(lbl_803CA870, s8 *, 0xE));
#endif
    M2C_FIELD(lbl_803C8E80, s32 *, 0x15EC) = (s32) (M2C_FIELD(lbl_803C8E80, s32 *, 0x15EC) | 0x2000);
    if (basesProcActiveCheck(lbl_803C8E80) != 0) {
#if TARGET_PC
        classChangeSpawnKind2(fe10_i2p(temp_r31), fe10_i2p(arg0));
#else
        classChangeSpawnKind2(temp_r31, arg0);
#endif
    } else if (sallyProcIsRunning() != 0) {
#if TARGET_PC
        classChangeSpawnKind4(fe10_i2p(temp_r31), fe10_i2p(arg0));
#else
        classChangeSpawnKind4(temp_r31, arg0);
#endif
    } else {
#if TARGET_PC
        classChangeSpawnKind0(fe10_i2p(temp_r31), fe10_i2p(arg0));
#else
        classChangeSpawnKind0(temp_r31, arg0);
#endif
    }
    return 0;
}

