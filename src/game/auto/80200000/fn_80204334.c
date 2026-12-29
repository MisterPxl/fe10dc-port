#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void unitSwapToAlternateClass(void *);
#else
M2C_UNK unitSwapToAlternateClass();
#endif
extern u8 lbl_803CA870[0x130];

void transformItemSwitchClassStepSell(void) {
#if TARGET_PC
    unitSwapToAlternateClass(fe10_p32((u32)M2C_FIELD(lbl_803CA870, s32 *, 4)));
#else
    unitSwapToAlternateClass(M2C_FIELD(lbl_803CA870, s32 *, 4));
#endif
}
