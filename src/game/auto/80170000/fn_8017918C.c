#include "game/names.h"
#include "game/auto/m2c_prelude.h"
void scrollArrowPositionSet(s8 *arg0, s32 arg1, s32 arg2) {
    M2C_FIELD(arg0, f32 *, 0x3C) = (f32) arg1;
    M2C_FIELD(arg0, f32 *, 0x40) = (f32) arg2;
}
