#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
M2C_UNK gModelQueueLayers(void *);
#if TARGET_PC
FE10_PROTO void gModelQueueShadowDraw(char *);
#else
M2C_UNK gModelQueueShadowDraw();
#endif
M2C_UNK sceneModelUpdate(void *);
#if TARGET_PC
FE10_PROTO void screenFadeQuadDrawRegister(int);
FE10_PROTO void actorAnimPositionBarDraw(char *, float, float);
#else
M2C_UNK screenFadeQuadDrawRegister();
M2C_UNK actorAnimPositionBarDraw();
#endif
extern f32 lbl_804CD230;
extern f32 lbl_804CD234;

void sceneModelDraw(s8 *arg0) {
    s8 *temp_r3;
    f32 a, b;

    sceneModelUpdate(arg0);
#if TARGET_PC
    temp_r3 = ((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x30)));
#else
    temp_r3 = M2C_FIELD(arg0, s8 **, 0x30);
#endif
    if ((temp_r3 != NULL) && ((s32) M2C_FIELD(temp_r3, s32 *, 0x44) != 0)) {
        gModelQueueLayers(temp_r3);
#if TARGET_PC
        gModelQueueShadowDraw(((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x30))));
#else
        gModelQueueShadowDraw(M2C_FIELD(arg0, s8 **, 0x30));
#endif
        screenFadeQuadDrawRegister(0x89);
        if (M2C_FIELD(arg0, u16 *, 0x38) & 2) {
            a = lbl_804CD230;
            b = lbl_804CD234;
#if TARGET_PC
            actorAnimPositionBarDraw(((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x30))), a, b);
#else
            actorAnimPositionBarDraw(M2C_FIELD(arg0, s8 **, 0x30), a, b);
#endif
        }
    }
}

