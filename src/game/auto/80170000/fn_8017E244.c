#include "game/names.h"
#include "game/auto/m2c_prelude.h"
void pointLightStartFadeOut(s8 *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x4C) = 0;
    M2C_FIELD(arg0, s32 *, 0x48) = arg1;
    M2C_FIELD(arg0, s32 *, 0x44) = 2;
}
