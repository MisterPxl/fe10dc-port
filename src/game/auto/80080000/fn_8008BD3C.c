#include "game/names.h"
#include "game/auto/m2c_prelude.h"
s8 *treeFindLowerBound(s8 *arg0, u16 *arg1, s8 **arg2, s8 *arg3, s8 *arg4) {
    s8 *var_r10;
    s8 *var_r11;

    *arg2 = NULL;
    var_r10 = arg0 + 4;
#if TARGET_PC
    /* host: the tree links are 32-bit window addresses at their Wii offsets
       (rJ fn_8008B60C.cpp, docs/port/P3_BOOT.md 3) */
    var_r11 = (s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 4));
#else
    var_r11 = M2C_FIELD(arg0, s8 **, 4);
#endif
    *arg3 = 1;
    *arg4 = 1;
    goto loop_4;
block_1:
    var_r10 = var_r11;
    if ((u16) *arg1 >= (u16) M2C_FIELD(var_r11, u16 *, 0xC)) {
        goto block_3;
    }
#if TARGET_PC
    var_r11 = (s8 *)fe10_p32(M2C_FIELD(var_r11, u32 *, 0));
#else
    var_r11 = M2C_FIELD(var_r11, s8 **, 0);
#endif
    *arg3 = 1;
    goto loop_4;
block_3:
    *arg2 = var_r11;
#if TARGET_PC
    var_r11 = (s8 *)fe10_p32(M2C_FIELD(var_r11, u32 *, 4));
#else
    var_r11 = M2C_FIELD(var_r11, s8 **, 4);
#endif
    *arg3 = 0;
    *arg4 = 0;
loop_4:
    if (var_r11 != NULL) {
        goto block_1;
    }
    return var_r10;
}
