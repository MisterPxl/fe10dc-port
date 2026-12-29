#include "game/names.h"
#include "game/auto/m2c_prelude.h"
u8 itemSlotWeight(s8 *arg0) {
    s32 var_r0;
    s8 var_r0_2;
    s8 *temp_r4;

#if TARGET_PC
    temp_r4 = ((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0)));
#else
    temp_r4 = M2C_FIELD(arg0, s8 **, 0);
#endif
    if (temp_r4 == NULL) {
        return 0U;
    }
    if (((u8) M2C_FIELD(arg0, u8 *, 5) >> 5U) & 1) {
        var_r0_2 = (s8) M2C_FIELD(arg0, u8 *, 0x21);
    } else {
        var_r0_2 = 0;
    }
    var_r0 = M2C_FIELD(temp_r4, u8 *, 0x1E) + var_r0_2;
    if (var_r0 > 0xFF) {
        var_r0 = 0xFF;
    }
    if (var_r0 < 1) {
        var_r0 = 1;
    }
    return (u8) var_r0;
}
