#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void muWalkFinish(void *);
#else
M2C_UNK muWalkFinish(s32);
#endif

#if TARGET_PC
void procMuWalkEndThunk(s8 *arg0) /* host: the running Proc* (process-script callback) */
#else
void procMuWalkEndThunk(s32 arg0)
#endif
{
    muWalkFinish(arg0);
}
