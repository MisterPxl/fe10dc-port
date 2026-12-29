#include "game/names.h"
#include "game/auto/m2c_prelude.h"
void armyListInit(s8 *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 8) = arg1;
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
}
