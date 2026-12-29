#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void gActorSetAlpha(void *, unsigned char);
FE10_PROTO void * procChildSpawnByPriority(void *, void *);
#else
M2C_UNK gActorSetAlpha();
s8 * procChildSpawnByPriority();
#endif
M2C_UNK nodeDestroy(void *);
#if TARGET_PC
FE10_PROTO void * nodeTableFirstResultForScript(void *, void *(*)(void *, void *), void *);
#else
s8 * nodeTableFirstResultForScript();
#endif
extern u8 procBuildNodeMatchTarget[0x14];
extern u8 lbl_8038AD88[0x20];

void sceneryEntryShow(
#if TARGET_PC
s8 *arg0, void *arg1, s32 arg2
#else
s8 *arg0, s32 arg1, s32 arg2
#endif
) {
    s8 *var_r3;

    if (arg2 == 0) {
        var_r3 = nodeTableFirstResultForScript(lbl_8038AD88, procBuildNodeMatchTarget, arg0);
        if (var_r3 != NULL) {
            nodeDestroy(var_r3);
        }
        gActorSetAlpha(arg0 + 0x14, 0xFF);
        return;
    }
    if ((s32) M2C_FIELD(arg0, u8 *, 0x1F) != 0xFF) {
        var_r3 = nodeTableFirstResultForScript(lbl_8038AD88, procBuildNodeMatchTarget, arg0);
        if (var_r3 != NULL) {
            if ((u8) M2C_FIELD(var_r3, u8 *, 0x3D) == 0xFF) {
                return;
            }
            goto block_9;
        }
        var_r3 = procChildSpawnByPriority(lbl_8038AD88, arg1);
block_9:
        M2C_FIELD(var_r3, u8 *, 0x3C) = (u8) M2C_FIELD(arg0, u8 *, 0x1F);
        M2C_FIELD(var_r3, u8 *, 0x3D) = 0xFF;
        M2C_FIELD(var_r3, s32 *, 0x34) = 0;
        M2C_FIELD(var_r3, s32 *, 0x38) = arg2;
#if TARGET_PC
        M2C_FIELD(var_r3, u32 *, 0x30) = fe10_c32((const void*)(arg0));
#else
        M2C_FIELD(var_r3, s8 **, 0x30) = arg0;
#endif
    }
}

