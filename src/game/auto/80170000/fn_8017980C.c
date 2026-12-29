#include "game/names.h"
#include "game/auto/m2c_prelude.h"
void scrollbarSetRect(s8 *arg0, s32 arg1, s32 arg2, s16 arg3) {
    M2C_FIELD(arg0, f32 *, 4) = (f32) arg1;
    M2C_FIELD(arg0, s16 *, 0x10) = arg3;
    M2C_FIELD(arg0, f32 *, 8) = (f32) arg2;
}
