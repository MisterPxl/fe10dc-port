#include "game/names.h"
#include "game/auto/m2c_prelude.h"
void battleEventCursorReset(s8 *arg0) {
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    M2C_FIELD(arg0, s8 *, 0xB) = 0;
}
