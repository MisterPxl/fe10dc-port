#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO int gActorFindBoneByName(void *, char *);
FE10_PROTO void gCameraRenderCommandAppend(int, void *, void *);
#else
s32 gActorFindBoneByName();
M2C_UNK gCameraRenderCommandAppend();
#endif
extern u8 waterDistortionDraw[0x3fc];
extern u8 lbl_8036B4C8[0x150];
extern u8 lbl_804CB8CA;

void waveWaterDrawQueue(
#if TARGET_PC
void *arg0
#else
s32 arg0
#endif
) {
    if ((gActorFindBoneByName(arg0, lbl_8036B4C8 + 0xC3) >= 0) && ((s8) lbl_804CB8CA != 0)) {
        gCameraRenderCommandAppend(5, waterDistortionDraw, arg0);
    }
}

