#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void procConfigModeSpawn(void *);
FE10_PROTO void procLockInc(void *);
#else
M2C_UNK procConfigModeSpawn();
M2C_UNK procLockInc(s32);
#endif

void reinforceProcStep7(s32 arg0) {
#if TARGET_PC
    procLockInc(fe10_i2p(arg0));
#else
    procLockInc(arg0);
#endif
#if TARGET_PC
    procConfigModeSpawn(fe10_i2p(arg0));
#else
    procConfigModeSpawn(arg0);
#endif
}
