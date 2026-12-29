#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void tplLoadAndBindFlags(void **, void *, unsigned int);
#else
M2C_UNK tplLoadAndBindFlags();
#endif

s32
#if TARGET_PC
*
#endif
sheetLoadWithPalette(
#if TARGET_PC
void *arg0, s32 arg1
#else
s32 arg0, s32 arg1
#endif
) {
#if TARGET_PC
    void *sp8;
#else
    s32 sp8;
#endif

    sp8 = 0;
    tplLoadAndBindFlags(&sp8, arg0, arg1);
#if TARGET_PC
    return fe10_p32((u32)(uintptr_t)sp8); /* tplLoadAndBindFlags stores a 32-bit handle */
#else
    return sp8;
#endif
}
