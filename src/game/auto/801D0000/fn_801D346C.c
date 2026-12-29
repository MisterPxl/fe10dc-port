#include "game/names.h"
#include "game/auto/m2c_prelude.h"
M2C_UNK procBaseEduExpSpawn(s32);

#if TARGET_PC
void procBaseEduExpSpawnThunk(s8 *arg0) /* host: the running Proc* (process-script callback) */
#else
void procBaseEduExpSpawnThunk(s32 arg0)
#endif
{
    procBaseEduExpSpawn(arg0);
}
