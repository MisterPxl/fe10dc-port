#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * procBaseSellShopSpawn(void *);
#else
M2C_UNK procBaseSellShopSpawn(s32);
#endif

#if TARGET_PC
void procBaseSellShopSpawnThunk(s8 *arg0) /* host: the running Proc* (process-script callback) */
#else
void procBaseSellShopSpawnThunk(s32 arg0)
#endif
{
    procBaseSellShopSpawn(arg0);
}
