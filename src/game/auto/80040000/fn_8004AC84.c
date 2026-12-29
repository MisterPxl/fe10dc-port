#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * muTransformSpawn(void *, void *);
FE10_PROTO int unitHoldsTransformItem(void *);
#else
M2C_UNK muTransformSpawn();
s32 unitHoldsTransformItem();
#endif
extern s8 *lbl_804CB3D8;

void transformStartAnimIfFlagged(s32 arg0) {
    if ((M2C_FIELD(lbl_804CB3D8, s32 *, 0x10C) & 0x800000) && (unitHoldsTransformItem(lbl_804CB3D8) == 0)) {
#if TARGET_PC
        muTransformSpawn(lbl_804CB3D8, fe10_i2p(arg0));
#else
        muTransformSpawn(lbl_804CB3D8, arg0);
#endif
    }
}
