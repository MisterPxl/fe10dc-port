#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void procMuDeadSpawn(void *, void *);
#else
M2C_UNK procMuDeadSpawn();
#endif
struct S870 { s32 a; s32 b; u8 pad[0x128]; };
extern struct S870 lbl_803CA870;

#if TARGET_PC
void procMuDeadSpawnForActive(s8 *arg0) /* host: the running Proc* (process-script callback) */
#else
void procMuDeadSpawnForActive(s32 arg0)
#endif
{
    procMuDeadSpawn(FE10_I2P(lbl_803CA870.a), arg0);
}

