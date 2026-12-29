#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO unsigned char eventStateIsBattle(void);
FE10_PROTO int procGrowSeqSpawn(void *);
#else
s32 eventStateIsBattle();
M2C_UNK procGrowSeqSpawn();
#endif

#if TARGET_PC
void growSeqSpawnIfNotBattle(s8 *arg0) /* host: the running Proc* (process-script callback) */
#else
void growSeqSpawnIfNotBattle(s32 arg0)
#endif
{
    if (eventStateIsBattle() == 0) {
        procGrowSeqSpawn(arg0);
    }
}
