#include "game/names.h"
#include "game/auto/m2c_prelude.h"
void battleSceneCounterInc(s8 *arg0) {
    M2C_FIELD(arg0, u8 *, 0xA0) = (u8) (M2C_FIELD(arg0, u8 *, 0xA0) + 1);
}
