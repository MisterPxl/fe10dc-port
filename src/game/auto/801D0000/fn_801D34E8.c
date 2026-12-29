#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * procBaseForgeShopSpawn(void *);
#else
M2C_UNK procBaseForgeShopSpawn(s32);
#endif

#if TARGET_PC
void procBaseForgeShopSpawnThunk(s8 *arg0) /* host: the running Proc* (process-script callback) */
#else
void procBaseForgeShopSpawnThunk(s32 arg0)
#endif
{
    procBaseForgeShopSpawn(arg0);
}
