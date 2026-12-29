#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void procAutoSpawn(int, void *, ...);
#else
M2C_UNK procAutoSpawn();
#endif

s32 nodeOpSpawnAuto(s8 *arg0) {
    s8 *temp_r5;
    s32 v;

#if TARGET_PC
    temp_r5 = ((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 4)));
#else
    temp_r5 = M2C_FIELD(arg0, s8 **, 4);
#endif
    v = M2C_FIELD(temp_r5, s32 *, 4);
#if TARGET_PC
    M2C_FIELD(arg0, u32 *, 4) = fe10_c32((const void*)((s8 *) (temp_r5 + 8)));
#else
    M2C_FIELD(arg0, s8 **, 4) = (s8 *) (temp_r5 + 8);
#endif
    procAutoSpawn(v, arg0, temp_r5);
    return 1;
}

