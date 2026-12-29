#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * procBMapBattleSpawn(void *);
FE10_PROTO void * procOnBtSeqSpawn(void *);
#else
M2C_UNK procBMapBattleSpawn(s32);
M2C_UNK procOnBtSeqSpawn(s32);
#endif
extern u8 lbl_803C8E80[0x1648];

#if TARGET_PC
void battleProcSpawnByMode(s8 *arg0) /* host: the running Proc* (process-script callback) */
#else
void battleProcSpawnByMode(s32 arg0)
#endif
{
    if (M2C_FIELD(lbl_803C8E80, s32 *, 0x15EC) & 0x80000000) {
        procOnBtSeqSpawn(arg0);
        return;
    }
    procBMapBattleSpawn(arg0);
    M2C_FIELD(lbl_803C8E80, s32 *, 0x15EC) = (s32) (M2C_FIELD(lbl_803C8E80, s32 *, 0x15EC) | 0x20000000);
}
