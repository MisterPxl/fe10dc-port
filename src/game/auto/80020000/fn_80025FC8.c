#include "game/auto/m2c_prelude.h"
#if TARGET_PC
s8 fn_80025FC8(s8 *arg0) { /* signed: -1 = keep the weather of the map */
    return M2C_FIELD(arg0, s8 *, 0xA5);
}
#else
u8 fn_80025FC8(s8 *arg0) {
    return M2C_FIELD(arg0, u8 *, 0xA5);
}
#endif
