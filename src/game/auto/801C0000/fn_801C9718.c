#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void warpRangeShowForSelf(void *);
#else
M2C_UNK warpRangeShowForSelf(s32);
#endif

void staffRangeOverlayStartThunk(s32 arg0) {
#if TARGET_PC
    warpRangeShowForSelf(fe10_i2p(arg0));
#else
    warpRangeShowForSelf(arg0);
#endif
}
