#include "game/names.h"
#include "game/auto/m2c_prelude.h"
void scriptPointProcInit(s8 *arg0) {
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
    M2C_FIELD(arg0, s8 *, 0x3C) = 1;
    M2C_FIELD(arg0, s8 *, 0x37) = 0;
}
