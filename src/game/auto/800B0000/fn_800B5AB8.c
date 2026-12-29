#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * gActorOwnerClip(void *);
FE10_PROTO int gAnimKeyEventAfter(void *, int, unsigned int);
FE10_PROTO float battleParamValue(void *, char *);
#else
s8 * gActorOwnerClip();
s32 gAnimKeyEventAfter();
f32 battleParamValue();
#endif
f32 battleSetupValue();
extern u8 lbl_803657E8[0x360];

s32 fxEntityAnimEndFrame(s8 *arg0) {
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r4;
    s32 var_r31;
    s32 var_r31_2;
    s8 *temp_r3;

    if ((s32) M2C_FIELD(arg0, s32 *, 0x78) == 0) {
        return 0;
    }
    temp_r4 = M2C_FIELD(arg0, s32 *, 0x30);
    if (temp_r4 == 0) {
        return 0;
    }
#if TARGET_PC
    if ((s8 *) ((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x7C))) == NULL)
#else
    if ((s8 *) M2C_FIELD(arg0, s8 **, 0x7C) == NULL)
#endif
    {
        return 0;
    }
#if TARGET_PC
    temp_r3 = gActorOwnerClip(fe10_i2p(temp_r4));
#else
    temp_r3 = gActorOwnerClip(temp_r4);
#endif
    if (temp_r3 == NULL) {
        return 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0x50) & 0x01000000) {
        var_r31_2 = (s32) ((f32) M2C_FIELD(temp_r3, s32 *, 0x18) - battleSetupValue(lbl_803657E8 + 0x1C1));
        temp_r3_2 = gAnimKeyEventAfter(temp_r3, 0, 0x18);
        if ((temp_r3_2 >= 0) && (var_r31_2 > temp_r3_2)) {
            var_r31_2 = temp_r3_2;
        }
        return var_r31_2;
    }
#if TARGET_PC
    if (fe10_ld16((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x7C)) + 8) & 0x800)   /* FE10BMotion record, big-endian */
#else
    if (M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x7C), u16 *, 8) & 0x800)
#endif
    {
#if TARGET_PC
        var_r31 = (s32) ((f32) M2C_FIELD(temp_r3, s32 *, 0x18) - battleParamValue(fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0x78)), lbl_803657E8 + 0x1C1));
#else
        var_r31 = (s32) ((f32) M2C_FIELD(temp_r3, s32 *, 0x18) - battleParamValue(M2C_FIELD(arg0, s32 *, 0x78), lbl_803657E8 + 0x1C1));
#endif
        temp_r3_3 = gAnimKeyEventAfter(temp_r3, 0, 0x18);
        if ((temp_r3_3 >= 0) && (var_r31 > temp_r3_3)) {
            var_r31 = temp_r3_3;
        }
        return var_r31;
    }
    return M2C_FIELD(temp_r3, s32 *, 0x18);
}
