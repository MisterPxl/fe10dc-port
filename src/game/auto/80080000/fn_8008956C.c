#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void fadeOverlayStartMapped(int, int);
#else
M2C_UNK fadeOverlayStartMapped();
#endif

u32 nodeOpFadeStartYieldOn7(s8 *arg0) {
    u8 temp_r31;
    s8 *temp_r4;

#if TARGET_PC
    temp_r4 = ((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 4)));
#else
    temp_r4 = M2C_FIELD(arg0, s8 **, 4);
#endif
    temp_r31 = (u8) ((u32) M2C_FIELD(temp_r4, u32 *, 0) >> 0x10U);
    fadeOverlayStartMapped(temp_r31, M2C_FIELD(temp_r4, s32 *, 4));
#if TARGET_PC
    M2C_FIELD(arg0, u32 *, 4) = fe10_c32((const void*)((s8 *) (((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 4))) + 8)));
#else
    M2C_FIELD(arg0, s8 **, 4) = (s8 *) (M2C_FIELD(arg0, s8 **, 4) + 8);
#endif
    return (u32) ((7 - temp_r31) | (temp_r31 - 7)) >> 0x1FU;
}
