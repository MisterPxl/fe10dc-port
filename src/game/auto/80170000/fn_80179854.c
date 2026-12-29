#include "game/names.h"
#include "game/auto/m2c_prelude.h"
void scrollbarSetDepth(s8 *arg0, f32 farg0) {
    M2C_FIELD(arg0, f32 *, 0xC) = farg0;
}
