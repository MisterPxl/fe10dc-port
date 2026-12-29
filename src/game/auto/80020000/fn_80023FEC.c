#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void nodeUnblock(void *);
#else
M2C_UNK nodeUnblock();
#endif
M2C_UNK infoPanelsHide();
#if TARGET_PC
FE10_PROTO void procLockDec(void *);
#else
M2C_UNK procLockDec(s32);
#endif

void reinforceProcUpdate2(s32 arg0) {
#if TARGET_PC
    procLockDec(fe10_i2p(arg0));
#else
    procLockDec(arg0);
#endif
    infoPanelsHide();
#if TARGET_PC
    nodeUnblock(fe10_i2p(arg0));
#else
    nodeUnblock(arg0);
#endif
}
