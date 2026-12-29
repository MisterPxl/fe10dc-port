#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void nodeUnblock(void *);
FE10_PROTO void battleMapActorShow(void *);
FE10_PROTO void battleMapActorHide(void *);
FE10_PROTO void battleSkyRelease(void *);
FE10_PROTO void battleSkyShow(void *);
FE10_PROTO void battleSkyHide(void *);
FE10_PROTO int fxEntityHasModel(void *);
FE10_PROTO s8 * postEffectFindByTagNumber(short);
#else
M2C_UNK nodeUnblock();
M2C_UNK battleMapActorShow();
M2C_UNK battleMapActorHide();
M2C_UNK battleSkyRelease();
M2C_UNK battleSkyShow();
M2C_UNK battleSkyHide();
s32 fxEntityHasModel();
s8 * postEffectFindByTagNumber();
#endif

void battleScenePostEffectUpdate(s8 *arg0) {
    s32 var_r31;
    s32 temp_r0;
    s32 var_r31_2;
    s8 *temp_r3;
    s32 *var_r30;
    s32 *var_r30_2;
    s8 *var_r29;

#if TARGET_PC
    var_r29 = ((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x18)));
#else
    var_r29 = M2C_FIELD(arg0, s8 **, 0x18);
#endif
    temp_r3 = postEffectFindByTagNumber(M2C_FIELD(arg0, u16 *, 0x34));
    if (temp_r3 != NULL) {
#if TARGET_PC
        if ((s32) M2C_FIELD(((s8 *)fe10_p32(M2C_FIELD(temp_r3, u32 *, 0x30))), u8 *, 0x2A) == 0)
#else
        if ((s32) M2C_FIELD(M2C_FIELD(temp_r3, s8 **, 0x30), u8 *, 0x2A) == 0)
#endif
        {
            temp_r0 = M2C_FIELD(arg0, s32 *, 0x30);
            switch (temp_r0) {                      /* irregular */
            case 0:
#if TARGET_PC
                battleMapActorHide(fe10_p32((u32)M2C_FIELD(var_r29, s32 *, 0x30)));
#else
                battleMapActorHide(M2C_FIELD(var_r29, s32 *, 0x30));
#endif
#if TARGET_PC
                battleSkyHide(fe10_p32((u32)M2C_FIELD(var_r29, s32 *, 0x34)));
#else
                battleSkyHide(M2C_FIELD(var_r29, s32 *, 0x34));
#endif
#if TARGET_PC
                battleSkyShow(fe10_p32((u32)M2C_FIELD(var_r29, s32 *, 0x38)));
#else
                battleSkyShow(M2C_FIELD(var_r29, s32 *, 0x38));
#endif
                var_r31 = 0;
                do {
                    if (var_r31 < 0) {
                        var_r30 = NULL;
                    } else {
#if TARGET_PC
                        var_r30 = ((s8 *)fe10_p32(M2C_FIELD(var_r29, u32 *, 0x3C)));
#else
                        var_r30 = M2C_FIELD(var_r29, s8 **, 0x3C);
#endif
                    }
                    if (fxEntityHasModel(var_r30) != 0) {
                        M2C_FIELD(var_r30, s32 *, 0x50) = (s32) (M2C_FIELD(var_r30, s32 *, 0x50) | 0x8000);
                    }
                    var_r31 += 1;
                    var_r29 += 4;
                } while (var_r31 < 2);
                break;
            case 1:
#if TARGET_PC
                battleMapActorShow(fe10_p32((u32)M2C_FIELD(var_r29, s32 *, 0x30)));
#else
                battleMapActorShow(M2C_FIELD(var_r29, s32 *, 0x30));
#endif
#if TARGET_PC
                battleSkyShow(fe10_p32((u32)M2C_FIELD(var_r29, s32 *, 0x34)));
#else
                battleSkyShow(M2C_FIELD(var_r29, s32 *, 0x34));
#endif
#if TARGET_PC
                battleSkyHide(fe10_p32((u32)M2C_FIELD(var_r29, s32 *, 0x38)));
#else
                battleSkyHide(M2C_FIELD(var_r29, s32 *, 0x38));
#endif
#if TARGET_PC
                battleSkyRelease(fe10_p32((u32)M2C_FIELD(var_r29, s32 *, 0x38)));
#else
                battleSkyRelease(M2C_FIELD(var_r29, s32 *, 0x38));
#endif
                var_r31_2 = 0;
                do {
                    if (var_r31_2 < 0) {
                        var_r30_2 = NULL;
                    } else {
#if TARGET_PC
                        var_r30_2 = ((s8 *)fe10_p32(M2C_FIELD(var_r29, u32 *, 0x3C)));
#else
                        var_r30_2 = M2C_FIELD(var_r29, s8 **, 0x3C);
#endif
                    }
                    if (fxEntityHasModel(var_r30_2) != 0) {
                        M2C_FIELD(var_r30_2, s32 *, 0x50) = (s32) (M2C_FIELD(var_r30_2, s32 *, 0x50) & 0xFFFF7FFF);
                    }
                    var_r31_2 += 1;
                    var_r29 += 4;
                } while (var_r31_2 < 2);
                break;
            }
            goto block_21;
        }
    } else {
block_21:
        nodeUnblock(arg0);
    }
}
