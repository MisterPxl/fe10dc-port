#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void * muTransformSpawn(void *, void *);
#else
M2C_UNK muTransformSpawn();
#endif
extern u8 lbl_803CA870[0x130];

#if TARGET_PC
void procMuTransferSpawnForActive(s8 *arg0) /* host: the running Proc* (process-script callback) */
#else
void procMuTransferSpawnForActive(s32 arg0)
#endif
{
#if TARGET_PC
    muTransformSpawn(fe10_p32((u32)M2C_FIELD(lbl_803CA870, s32 *, 0)), arg0);
#else
    muTransformSpawn(M2C_FIELD(lbl_803CA870, s32 *, 0), arg0);
#endif
}

