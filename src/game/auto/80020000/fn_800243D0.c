#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void procLockInc(void *);
#else
M2C_UNK procLockInc(s32);
#endif

void procLockIncThunk(
#if TARGET_PC
void *arg0
#else
s32 arg0
#endif
) {
    procLockInc(arg0);
}
