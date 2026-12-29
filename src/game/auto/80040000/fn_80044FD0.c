#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
u8 *selectedItemSlotAddress(s8 *arg0) {
#if TARGET_PC
    return ((u8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0))) + M2C_FIELD(arg0, s8 *, 0xE) * 0x28 + 0x1BC;
#else
    return M2C_FIELD(arg0, u8 **, 0) + M2C_FIELD(arg0, s8 *, 0xE) * 0x28 + 0x1BC;
#endif
}
