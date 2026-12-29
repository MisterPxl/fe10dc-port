#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void procFogChangeStep(void *);
#else
M2C_UNK procFogChangeStep(s32);
#endif

#if TARGET_PC
void procFogChangeUpdate(s8 *arg0) /* host: the running Proc* (process-script callback) */
#else
void procFogChangeUpdate(s32 arg0)
#endif
{
    procFogChangeStep(arg0);
}
