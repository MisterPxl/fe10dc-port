#include "game/names.h"
#include "game/auto/m2c_prelude.h"
void effectSetSlot(s8 *arg0, s32 arg1, s32 arg2) {
#if TARGET_PC   /* +0x30 is a 32-bit slot */
    M2C_FIELD(((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x30)) + (arg1 * 4)), s32 *, 0xA4) = arg2;
#else
    M2C_FIELD((M2C_FIELD(arg0, s32 *, 0x30) + (arg1 * 4)), s32 *, 0xA4) = arg2;
#endif
}
