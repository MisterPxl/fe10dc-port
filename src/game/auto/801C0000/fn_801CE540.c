#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO int unitStatusAnyActiveAlt(unsigned short *);
#else
s32 unitStatusAnyActiveAlt();
#endif

s32 fighterHpBelowTwentyPercentOrStatus(s8 *arg0) {
    s32 var_r5;
    s8 *temp_r4;

#if TARGET_PC
    temp_r4 = ((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0)));
#else
    temp_r4 = M2C_FIELD(arg0, s8 **, 0);
#endif
    if (temp_r4 != NULL) {
        var_r5 = M2C_FIELD(temp_r4, s32 *, 0x3F0);
    } else {
        var_r5 = 0;
    }
    if (var_r5 != 0) {
        if ((s32) (M2C_FIELD(arg0, s16 *, 6) * 0x64) < (s32) (M2C_FIELD(arg0, s16 *, 0xC) * 0x14)) {
            return 1;
        }
#if TARGET_PC
        if (unitStatusAnyActiveAlt(fe10_i2p(var_r5 + 0x110)) != 0) {
#else
        if (unitStatusAnyActiveAlt(var_r5 + 0x110) != 0) {
#endif
            return 1;
        }
        goto block_8;
    }
block_8:
    return 0;
}
