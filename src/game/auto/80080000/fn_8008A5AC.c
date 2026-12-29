#include "game/names.h"
#include "game/auto/m2c_prelude.h"
void streamWriteU8(s8 *arg0, s8 arg1) {
    s8 *temp_r5;

#if TARGET_PC
    temp_r5 = (s8 *)(*(u8 **)((u8 *)arg0 + 8));   /* MemStream.cur (host layout, rD fn_80089AA8.cpp) */
#else
    temp_r5 = M2C_FIELD(arg0, s8 **, 4);
#endif
    *temp_r5 = arg1;
#if TARGET_PC
    (*(u8 **)((u8 *)arg0 + 8)) = (u8 *)(temp_r5 + 1);
#else
    M2C_FIELD(arg0, s8 **, 4) = (s8 *) (temp_r5 + 1);
#endif
}
