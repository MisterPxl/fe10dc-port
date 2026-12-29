#include "game/names.h"
#include "game/auto/m2c_prelude.h"
s32 nodeOpDebugPrint(s8 *arg0) {
    M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) + 8);
    return 1;
}
