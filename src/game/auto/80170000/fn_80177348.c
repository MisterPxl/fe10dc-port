#include "game/names.h"
#include "game/auto/m2c_prelude.h"
void procLeafDtor(s8 *arg0) {
    s8 *temp_r4;

#if TARGET_PC
    temp_r4 = ((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x30)));
#else
    temp_r4 = M2C_FIELD(arg0, s8 **, 0x30);
#endif
    M2C_FIELD(temp_r4, s32 *, 0x30) = (s32) (M2C_FIELD(temp_r4, s32 *, 0x30) - 1);
}
