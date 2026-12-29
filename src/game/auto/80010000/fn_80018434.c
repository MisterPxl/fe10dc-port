#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO int gParticleFirstPartDraw(void *, int);
FE10_PROTO void gModelLayerDraw(unsigned int *, int);
#else
s32 gParticleFirstPartDraw();
M2C_UNK gModelLayerDraw();
#endif

void gModelTranslucentLayerCallback(
#if TARGET_PC
void *arg0
#else
s32 arg0
#endif
) {
    if (gParticleFirstPartDraw(arg0, 2) == 0) {
        gModelLayerDraw(arg0, 2);
    }
}

