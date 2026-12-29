#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void unitSwapToAlternateClass(void *);
#else
M2C_UNK unitSwapToAlternateClass();
#endif
#if TARGET_PC
FE10_PROTO s32 unitHoldsTransformItem(void *);
#else
s32 unitHoldsTransformItem();
#endif
extern u8 lbl_803CA870[0x130];

void unitTransformSwapBothClasses(void) {
#if TARGET_PC
    if ((M2C_FIELD(((s8 *)fe10_p32(M2C_FIELD(lbl_803CA870, u32 *, 0))), s32 *, 0x10C) & 0x800000) && (unitHoldsTransformItem(((s8 *)fe10_p32(M2C_FIELD(lbl_803CA870, u32 *, 0)))) == 0)) {
        unitSwapToAlternateClass(((s8 *)fe10_p32(M2C_FIELD(lbl_803CA870, u32 *, 0))));
    }
    if ((M2C_FIELD(((s8 *)fe10_p32(M2C_FIELD(lbl_803CA870, u32 *, 4))), s32 *, 0x10C) & 0x800000) && (unitHoldsTransformItem(((s8 *)fe10_p32(M2C_FIELD(lbl_803CA870, u32 *, 4)))) == 0)) {
        unitSwapToAlternateClass(((s8 *)fe10_p32(M2C_FIELD(lbl_803CA870, u32 *, 4))));
    }
#else
    if ((M2C_FIELD(M2C_FIELD(lbl_803CA870, s8 **, 0), s32 *, 0x10C) & 0x800000) && (unitHoldsTransformItem() == 0)) {
        unitSwapToAlternateClass(M2C_FIELD(lbl_803CA870, s8 **, 0));
    }
    if ((M2C_FIELD(M2C_FIELD(lbl_803CA870, s8 **, 4), s32 *, 0x10C) & 0x800000) && (unitHoldsTransformItem() == 0)) {
        unitSwapToAlternateClass(M2C_FIELD(lbl_803CA870, s8 **, 4));
    }
#endif
}
