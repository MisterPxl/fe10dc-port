#include "game/names.h"
#include "game/auto/m2c_prelude.h"
void scrollArrowSetDepth(s8 *arg0, f32 farg0) {
    M2C_FIELD(arg0, f32 *, 0x44) = farg0;
}
