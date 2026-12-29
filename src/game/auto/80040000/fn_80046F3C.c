#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void procBuildPitFallSpawn(int, int, void *);
#else
M2C_UNK procBuildPitFallSpawn();
#endif

void buildPitFallAtFloatPos(s8 *arg0) {
    procBuildPitFallSpawn((s32) M2C_FIELD(arg0, f32 *, 0x30), (s32) M2C_FIELD(arg0, f32 *, 0x34), arg0);
}
