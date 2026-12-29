#include "game/names.h"
#include "game/auto/m2c_prelude.h"
M2C_UNK numberReadoutDraw(s32, s32, f32, f32);

void numberReadoutDrawThunk(s32 arg0, s32 arg1, f32 arg2, f32 arg3) {
    numberReadoutDraw(arg0, arg1, arg2, arg3);
}
