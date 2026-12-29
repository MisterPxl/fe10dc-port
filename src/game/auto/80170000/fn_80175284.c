#include "game/names.h"
#include "game/auto/m2c_prelude.h"
u8 askWindowGetColour(s8 *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x25);
}
