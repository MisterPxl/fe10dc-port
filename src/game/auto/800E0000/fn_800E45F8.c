#include "game/names.h"
#include "game/auto/m2c_prelude.h"
s32 effectTaskClearIdIfMatch(s8 *arg0, u16 *arg1) {
    s8 *temp_r5;

#if TARGET_PC
    temp_r5 = ((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x30)));
#else
    temp_r5 = M2C_FIELD(arg0, s8 **, 0x30);
#endif
    if ((u16) *arg1 == (u16) M2C_FIELD(temp_r5, u16 *, 4)) {
        M2C_FIELD(temp_r5, u16 *, 4) = 0U;
    }
    return 0;
}
