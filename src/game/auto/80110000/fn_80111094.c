#include "game/names.h"
#include "game/auto/m2c_prelude.h"
u32 itemSlotSellPrice(s8 *arg0) {
    u16 var_r4;
    u32 temp_r3;
    s8 *temp_r5;

#if TARGET_PC
    temp_r5 = ((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0)));
#else
    temp_r5 = M2C_FIELD(arg0, s8 **, 0);
#endif
    var_r4 = 0;
    if (temp_r5 != NULL) {
        var_r4 = M2C_FIELD(temp_r5, u16 *, 0x10);
    }
    temp_r3 = (u32) (var_r4 * M2C_FIELD(arg0, u8 *, 4)) >> 1U;
    if (temp_r3 < 1U) {
        return 1U;
    }
    return temp_r3;
}
