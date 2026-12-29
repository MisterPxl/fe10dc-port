#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void unitSwapToAlternateClass(void *);
#else
M2C_UNK unitSwapToAlternateClass();
#endif
extern u8 lbl_803C8E80[0x1648];

void askTransformSecondSideSwap(void) {
#if TARGET_PC
    unitSwapToAlternateClass(fe10_p32((u32)M2C_FIELD(lbl_803C8E80, s32 *, 0x890)));
#else
    unitSwapToAlternateClass(M2C_FIELD(lbl_803C8E80, s32 *, 0x890));
#endif
}
