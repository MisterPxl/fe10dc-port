#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void tplRelease(void **);
#else
M2C_UNK tplRelease();
#endif

void sheetHandleRelease(
#if TARGET_PC
void *arg0
#else
s32 arg0
#endif
) {
#if TARGET_PC
    void *sp8;
#else
    s32 sp8;
#endif

    sp8 = arg0;
    tplRelease(&sp8);
}
