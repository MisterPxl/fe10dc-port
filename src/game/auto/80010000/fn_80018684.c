#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void gSceneDrawPassSet(int);
#else
M2C_UNK gSceneDrawPassSet();
#endif

s32 gModelPassStateEnd(s32 *arg0) {
    if (!(*arg0 & 0xE00273C0)) {
        return 0;
    }
    gSceneDrawPassSet(-1);
    return 1;
}
