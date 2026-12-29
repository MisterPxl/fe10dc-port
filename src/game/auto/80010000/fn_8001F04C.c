#include "game/names.h"
#include "game/auto/m2c_prelude.h"
s32 lerpInt(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    return arg0 + ((s32) (arg3 * (arg1 - arg0)) / arg2);
}
