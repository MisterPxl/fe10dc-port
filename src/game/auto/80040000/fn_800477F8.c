#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * muTransformSpawn(void *, void *);
#else
M2C_UNK muTransformSpawn();
#endif
s8 unitGetTransformGauge(s8*);
#if TARGET_PC
FE10_PROTO int unitTransformGaugeAtLimit(void *);
#else
s32 unitTransformGaugeAtLimit();
#endif
extern u8 lbl_803C8E80[0x1648];

#if TARGET_PC
s32 askTransformCheckSecondSide(s8 *arg0) /* host: the running Proc* (process-script callback) */
#else
s32 askTransformCheckSecondSide(s32 arg0)
#endif
{
    s8 *temp_r31;

    if (M2C_FIELD(lbl_803C8E80, s32 *, 0x15EC) & 0x100) {
        return 0;
    }
#if TARGET_PC
    temp_r31 = ((s8 *)fe10_p32(M2C_FIELD(lbl_803C8E80, u32 *, 0x890)));
#else
    temp_r31 = M2C_FIELD(lbl_803C8E80, s8 **, 0x890);
#endif
    if (temp_r31 == NULL) {
        return 0;
    }
    if ((s8) M2C_FIELD(temp_r31, u8 *, 0x114) == 0) {
        return 0;
    }
    if ((unitTransformGaugeAtLimit(temp_r31) != 0) && (unitGetTransformGauge(temp_r31) == 0)) {
        muTransformSpawn(temp_r31, arg0);
        return 1;
    }
    return 0;
}
