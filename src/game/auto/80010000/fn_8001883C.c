#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void gSceneDrawPassSet(int);
#else
M2C_UNK gSceneDrawPassSet();
#endif

s32 gMaterialPassStateEnd(s8 *arg0) {
    if (arg0 == NULL) {
        return 0;
    }
    if (!(M2C_FIELD(arg0, u16 *, 4) & 0xE038)) {
        return 0;
    }
    gSceneDrawPassSet(-1);
    return 1;
}
