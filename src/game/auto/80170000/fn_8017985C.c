#include "game/names.h"
#include "game/auto/m2c_prelude.h"
void scrollbarSetTotalRows(s8 *arg0, s16 arg1) {
    M2C_FIELD(arg0, s16 *, 0x12) = arg1;
}
