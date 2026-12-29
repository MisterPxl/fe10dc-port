#include "game/names.h"
#include "game/auto/m2c_prelude.h"
M2C_UNK gfxStateBegin();
M2C_UNK gfxStateEnd();
#if TARGET_PC
FE10_PROTO void gfxStateLoadTexture(void *, unsigned short);
#else
M2C_UNK gfxStateLoadTexture();
#endif

void gfxSelectScreenMatrix(void) {
    gfxStateBegin();
    gfxStateLoadTexture(0, 0x13);
    gfxStateEnd();
}
