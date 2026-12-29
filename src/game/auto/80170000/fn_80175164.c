#include "game/names.h"
#include "game/auto/m2c_prelude.h"
s16 menuNodeCloseFramesGet(s8 *arg0) {
    return M2C_FIELD(arg0, s16 *, 0x1E);
}
