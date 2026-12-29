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
extern s8 *lbl_804CB3D8;

void transformSwapClassIfFlagged(void) {
#if TARGET_PC
    if ((M2C_FIELD(lbl_804CB3D8, s32 *, 0x10C) & 0x800000) && (unitHoldsTransformItem(lbl_804CB3D8) == 0)) {
        unitSwapToAlternateClass(lbl_804CB3D8);
    }
#else
    if ((M2C_FIELD(lbl_804CB3D8, s32 *, 0x10C) & 0x800000) && (unitHoldsTransformItem() == 0)) {
        unitSwapToAlternateClass(lbl_804CB3D8);
    }
#endif
}
