#include "game/names.h"
#include "game/auto/m2c_prelude.h"
void scrollArrowSetDirection(s8 *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x4C) = arg1;
}
