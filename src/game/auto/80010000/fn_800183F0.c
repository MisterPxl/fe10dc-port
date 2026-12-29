#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
#ifdef __cplusplus
extern "C"
#endif
int fe10_sprite_actor(void *actor);   /* mod: 2.5D sprites (rE fn_800F7890.cpp), 1 = drawn */
FE10_PROTO int gParticleFirstPartDraw(void *, int);
FE10_PROTO void gModelLayerDraw(unsigned int *, int);
#else
s32 gParticleFirstPartDraw();
M2C_UNK gModelLayerDraw();
#endif

void gModelOpaqueLayerCallback(
#if TARGET_PC
void *arg0
#else
s32 arg0
#endif
) {
#if TARGET_PC
    if (fe10_sprite_actor(arg0)) return;
#endif
    if (gParticleFirstPartDraw(arg0, 1) == 0) {
        gModelLayerDraw(arg0, 1);
    }
}

