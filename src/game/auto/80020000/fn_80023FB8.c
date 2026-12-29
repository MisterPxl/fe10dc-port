#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void procJyokyoSpawn(void *);
FE10_PROTO void procLockInc(void *);
#else
M2C_UNK procJyokyoSpawn();
M2C_UNK procLockInc(s32);
#endif

void reinforceProcStep6(s32 arg0) {
#if TARGET_PC
    procLockInc(fe10_i2p(arg0));
#else
    procLockInc(arg0);
#endif
#if TARGET_PC
    procJyokyoSpawn(fe10_i2p(arg0));
#else
    procJyokyoSpawn(arg0);
#endif
}
