#include "game/names.h"
#include "game/auto/m2c_prelude.h"
void openingLogoFadeOutInit(s8 *arg0) {
    M2C_FIELD(arg0, s32 *, 0x34) = 2;
    M2C_FIELD(arg0, s32 *, 0x38) = 2;
    M2C_FIELD(arg0, s32 *, 0x40) = 0x3C;
}
