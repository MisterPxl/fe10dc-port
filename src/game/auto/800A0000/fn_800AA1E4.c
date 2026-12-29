#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void * spriteCreateActive(void *, void *);
#else
s8 * spriteCreateActive();
#endif
f32 battleSetupValue();
#if TARGET_PC
FE10_PROTO int battleSkyLoadByKey(void *, char *);
#else
M2C_UNK battleSkyLoadByKey();
#endif
s16 effectIdAllocate();
#if TARGET_PC
FE10_PROTO void postEffectFadeToOff(char *, short);
FE10_PROTO int * postEffectCreate(int, void *);
#else
M2C_UNK postEffectFadeToOff();
s8 * postEffectCreate();
#endif
extern u8 lbl_803653B8[0x88];
extern u8 lbl_803821E0[0x18];

void battleScenePostEffectStart(s8 *arg0, s32 arg1) {
    s16 temp_r31;
    s32 var_r30;
    s8 *temp_r3;
    s8 *temp_r3_2;

    temp_r31 = effectIdAllocate();
    if (arg1 != 0) {
#if TARGET_PC
        if ((s32) M2C_FIELD(((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x38))), u8 *, 0x30) == 0)
#else
        if ((s32) M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x38), u8 *, 0x30) == 0)
#endif
        {
#if TARGET_PC
            battleSkyLoadByKey(((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x38))), fe10_i2p(arg1));
#else
            battleSkyLoadByKey(M2C_FIELD(arg0, s8 **, 0x38), arg1);
#endif
            var_r30 = 0;
            goto block_5;
        }
    }
#if TARGET_PC
    else if ((s32) M2C_FIELD(((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x38))), u8 *, 0x30) != 0)
#else
    else if ((s32) M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x38), u8 *, 0x30) != 0)
#endif
    {
        var_r30 = 1;
block_5:
        temp_r3 = spriteCreateActive(lbl_803821E0, arg0);
        M2C_FIELD(temp_r3, s16 *, 0x34) = temp_r31;
        M2C_FIELD(temp_r3, s32 *, 0x30) = var_r30;
        temp_r3_2 = postEffectCreate(2, arg0);
        if (temp_r3_2 != NULL) {
            postEffectFadeToOff(temp_r3_2, (s32) battleSetupValue(lbl_803653B8 + 0x7C));
            M2C_FIELD(temp_r3_2, s16 *, 0x3C) = temp_r31;
        }
    }
}

