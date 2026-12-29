#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void procCpVersusSpawn(void *);
#else
M2C_UNK procCpVersusSpawn(s32);
#endif

#if TARGET_PC
void procCpVersusSpawnThunk(s8 *arg0) /* host: the running Proc* (process-script callback) */
#else
void procCpVersusSpawnThunk(s32 arg0)
#endif
{
    procCpVersusSpawn(arg0);
}
