#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO s8 * unitFindByPersonName(void *);
#else
s8 * unitFindByPersonName(s32);
#endif

s32 aiPersonUnitTargetable(s32 arg0) {
    s32 temp_r3;
    s8 *temp_r3_2;

#if TARGET_PC
    temp_r3_2 = unitFindByPersonName(fe10_i2p(arg0));
#else
    temp_r3_2 = unitFindByPersonName(arg0);
#endif
    if (temp_r3_2 == NULL) {
        return 0;
    }
    temp_r3 = M2C_FIELD(temp_r3_2, s32 *, 0x10C);
    if (temp_r3 & 4) {
        return 1;
    }
    return (temp_r3 & 0x98) == 0;
}
