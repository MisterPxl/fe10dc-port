#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void procEpilogueSpawn(void *);
#else
M2C_UNK procEpilogueSpawn(s32);
#endif

#if TARGET_PC
void grandFinaleProcEpilogue(s8 *arg0) /* host: the running Proc* (process-script callback) */
#else
void grandFinaleProcEpilogue(s32 arg0)
#endif
{
    procEpilogueSpawn(arg0);
}
