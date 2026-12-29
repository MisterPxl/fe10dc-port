#include "game/names.h"
#include "game/auto/m2c_prelude.h"
void captionPanelSetPosition(s8 *arg0, f32 farg0, f32 farg1, f32 farg2) {
    M2C_FIELD(arg0, f32 *, 8) = farg0;
    M2C_FIELD(arg0, f32 *, 0xC) = farg1;
    M2C_FIELD(arg0, f32 *, 0x10) = farg2;
}
