#include "game/names.h"
#include "game/auto/m2c_prelude.h"
M2C_UNK capacityRingGaugeDraw(s32, f32, f32, f32);

void capacityRingGaugeDrawThunk(s32 arg0, f32 arg1, f32 arg2, f32 arg3) {
    capacityRingGaugeDraw(arg0, arg1, arg2, arg3);
}
