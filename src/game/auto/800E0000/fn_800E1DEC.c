#include "game/names.h"
#include "game/auto/m2c_prelude.h"
void procSfxWatchInit(s8 *arg0) {
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
    M2C_FIELD(arg0, s32 *, 0x34) = 0;
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
}
