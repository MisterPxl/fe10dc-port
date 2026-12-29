#include "game/names.h"
#include "game/auto/m2c_prelude.h"
M2C_UNK procBaseAssignSkillSpawn(s32);

#if TARGET_PC
void procBaseAssignSkillSpawnThunk(s8 *arg0) /* host: the running Proc* (process-script callback) */
#else
void procBaseAssignSkillSpawnThunk(s32 arg0)
#endif
{
    procBaseAssignSkillSpawn(arg0);
}
