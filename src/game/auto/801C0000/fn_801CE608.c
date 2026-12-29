#include "game/names.h"
#include "game/auto/m2c_prelude.h"
s32 fighterHpEqualsField0A(s8 *arg0) {
    return M2C_FIELD(arg0, s16 *, 6) == M2C_FIELD(arg0, s16 *, 0xA);
}
