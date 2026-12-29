#include "game/names.h"
#include "game/auto/m2c_prelude.h"
void eventClearBuffer(s8 *arg0) {
    M2C_FIELD(arg0, s8 *, 0x804) = 0;
    M2C_FIELD(arg0, s16 *, 0) = 0;
    M2C_FIELD(arg0, s16 *, 2) = 0;
    M2C_FIELD(arg0, s32 *, 0x800) = 0;
    M2C_FIELD(arg0, s8 *, 4) = 0;
    M2C_FIELD(arg0, s16 *, 6) = 0;
}
