#include "game/names.h"
#include "game/auto/m2c_prelude.h"
void saveSlotIdsClear(s8 *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = -1;
    M2C_FIELD(arg0, s32 *, 4) = -1;
}
