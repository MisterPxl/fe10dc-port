#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void gameHeapFree(void *);
#else
M2C_UNK gameHeapFree();
#endif

void effectNameBannerBufferFree(s8 *arg0) {
    s32 temp_r0;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x60);
    if (temp_r0 != 0) {
#if TARGET_PC
        gameHeapFree(fe10_i2p(temp_r0));
#else
        gameHeapFree(temp_r0);
#endif
        M2C_FIELD(arg0, s32 *, 0x60) = 0;
    }
}
