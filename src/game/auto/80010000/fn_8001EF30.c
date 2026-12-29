#include "game/names.h"
#include "game/auto/m2c_prelude.h"
f32 lerpFloat(f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    return farg0 + ((farg3 * (farg1 - farg0)) / farg2);
}
