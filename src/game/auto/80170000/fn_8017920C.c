#include "game/names.h"
#include "game/auto/m2c_prelude.h"
void scrollArrowSetAlpha(s8 *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 0x39) = arg1;
}
