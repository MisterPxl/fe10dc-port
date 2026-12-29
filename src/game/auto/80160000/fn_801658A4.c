#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void gameHeapFree(void *, ...);
#else
M2C_UNK gameHeapFree();
#endif
extern u8 lbl_804183F0[0x250];
extern s32 lbl_804CB8C4;

void aiStateRelease(void) {
    M2C_FIELD(lbl_804183F0, s8 *, 2) = 0;
#if TARGET_PC
    gameHeapFree(fe10_i2p(lbl_804CB8C4), lbl_804183F0);
#else
    gameHeapFree(lbl_804CB8C4, lbl_804183F0);
#endif
    lbl_804CB8C4 = 0;
}
