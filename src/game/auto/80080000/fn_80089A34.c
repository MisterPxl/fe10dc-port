#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void nodeDestroy(void *);
#else
M2C_UNK nodeDestroy(s32);
#endif

s32 nodeOpDestroySelf(s32 arg0) {
#if TARGET_PC
    nodeDestroy(fe10_i2p(arg0));
#else
    nodeDestroy(arg0);
#endif
    return 1;
}
