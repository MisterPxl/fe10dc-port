#include "game/names.h"
#include "game/auto/m2c_prelude.h"
M2C_UNK gfxStateBegin();
M2C_UNK gfxStateEnd();
#if TARGET_PC
FE10_PROTO void gfxDepthAdd(float);
#else
M2C_UNK gfxDepthAdd();
#endif

void gfxDepthAddInState(f32 farg0) {
    gfxStateBegin();
    gfxDepthAdd(farg0);
    gfxStateEnd();
}
