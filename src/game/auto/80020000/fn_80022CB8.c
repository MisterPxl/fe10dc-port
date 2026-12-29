#include "game/names.h"
#include "game/auto/m2c_prelude.h"
void discErrorRequestComplete(s8 *arg0, s8 *arg1) {
    s8 *temp_r5;

#if TARGET_PC
    temp_r5 = ((s8 *)fe10_p32(M2C_FIELD(arg1, u32 *, 0x2C)));
#else
    temp_r5 = M2C_FIELD(arg1, s8 **, 0x2C);
#endif
#if TARGET_PC
    M2C_FIELD(arg1, u32 *, 0x2C) = fe10_c32((const void*)(arg0));
#else
    M2C_FIELD(arg1, s8 **, 0x2C) = arg0;
#endif
    *temp_r5 = 1;
}
