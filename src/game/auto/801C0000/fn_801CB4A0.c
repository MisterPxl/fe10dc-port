#include "game/names.h"
#include "game/auto/m2c_prelude.h"
void procBuildBrightStep(s8 *arg0) {
    M2C_FIELD(arg0, s32 *, 0x34) = 0;
#if TARGET_PC
    M2C_FIELD(arg0, s32 *, 0x3C) = (s32) M2C_FIELD(((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x30))), u8 *, 0xCD);
#else
    M2C_FIELD(arg0, s32 *, 0x3C) = (s32) M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x30), u8 *, 0xCD);
#endif
}
