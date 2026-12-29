#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void filePreloadByName(char *, int);
#else
M2C_UNK filePreloadByName();
#endif
extern u8 lbl_8036B0D0[0xf];

void aiDataPreload(void) {
    filePreloadByName(lbl_8036B0D0, 0xC20);
}
