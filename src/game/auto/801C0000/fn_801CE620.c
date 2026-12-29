#include "game/names.h"
#include "game/auto/m2c_prelude.h"
u8 battleFighterArmyKind(s8 **arg0) {
    s8 *var_r3;
    s8 *temp_r4;
    s8 *var_r5;

#if TARGET_PC   /* Handle.obj: 32-bit slot */
    temp_r4 = (s8 *)fe10_p32(*(u32 *)arg0);
#else
    temp_r4 = *arg0;
#endif
    var_r5 = NULL;
    if (temp_r4 != NULL) {
#if TARGET_PC
        var_r3 = ((s8 *)fe10_p32(M2C_FIELD(temp_r4, u32 *, 0x3F0)));
#else
        var_r3 = M2C_FIELD(temp_r4, s8 **, 0x3F0);
#endif
    } else {
        var_r3 = NULL;
    }
    if (var_r3 != NULL) {
#if TARGET_PC
        var_r5 = ((s8 *)fe10_p32(M2C_FIELD(var_r3, u32 *, 0xF4)));
#else
        var_r5 = M2C_FIELD(var_r3, s8 **, 0xF4);
#endif
    } else if (temp_r4 != NULL) {
#if TARGET_PC
        var_r5 = ((s8 *)fe10_p32(M2C_FIELD(temp_r4, u32 *, 0xF4)));
#else
        var_r5 = M2C_FIELD(temp_r4, s8 **, 0xF4);
#endif
    }
    if (var_r5 == NULL) {
        return 0U;
    }
    return M2C_FIELD(var_r5, u8 *, 8);
}
