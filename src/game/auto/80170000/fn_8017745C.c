#include "game/names.h"
#include "game/auto/m2c_prelude.h"
void timerNodeReset(s8 *arg0) {
    M2C_FIELD(arg0, s16 *, 0x30) = 0;
}
