#include "game/names.h"
#include "game/auto/m2c_prelude.h"
u8 streamReadU8(s8 *arg0) {
    u8 *temp_r4;

#if TARGET_PC
    temp_r4 = (*(u8 **)((u8 *)arg0 + 8));   /* MemStream.cur (host layout, rD fn_80089AA8.cpp) */
#else
    temp_r4 = M2C_FIELD(arg0, u8 **, 4);
#endif
#if TARGET_PC
    (*(u8 **)((u8 *)arg0 + 8)) = temp_r4 + 1;
#else
    M2C_FIELD(arg0, u8 **, 4) = (u8 *) (temp_r4 + 1);
#endif
    return *temp_r4;
}
