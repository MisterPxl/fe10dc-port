#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void unitSwapToAlternateClass(void *);
FE10_PROTO int unitHoldsTransformItem(void *);
#else
M2C_UNK unitSwapToAlternateClass();
s32 unitHoldsTransformItem();
#endif
extern u8 lbl_803CA870[0x130];

void transformItemSwitchClassStepTrade(void) {
    s8 *temp_r31;
    s8 *temp_r30;

#if TARGET_PC
    temp_r30 = ((s8 *)fe10_p32(M2C_FIELD(lbl_803CA870, u32 *, 0)));
#else
    temp_r30 = M2C_FIELD(lbl_803CA870, s8 **, 0);
#endif
#if TARGET_PC
    temp_r31 = ((s8 *)fe10_p32(M2C_FIELD(lbl_803CA870, u32 *, 4)));
#else
    temp_r31 = M2C_FIELD(lbl_803CA870, s8 **, 4);
#endif
    if ((temp_r30 != NULL) && (M2C_FIELD(temp_r30, s32 *, 0x10C) & 0x800000) && (unitHoldsTransformItem(temp_r30) == 0)) {
        unitSwapToAlternateClass(temp_r30);
    }
    if ((temp_r31 != NULL) && (M2C_FIELD(temp_r31, s32 *, 0x10C) & 0x800000) && (unitHoldsTransformItem(temp_r31) == 0)) {
        unitSwapToAlternateClass(temp_r31);
    }
}
