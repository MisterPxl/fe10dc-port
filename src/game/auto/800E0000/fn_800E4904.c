#include "game/names.h"
#include "game/auto/m2c_prelude.h"
void effectSetSlotAlt(
#if TARGET_PC
s8 *arg0, s32 arg1, void *arg2
#else
s8 *arg0, s32 arg1, s32 arg2
#endif
) {
#if TARGET_PC   /* +0x30 is a 32-bit slot; the stored value is a pointer slot too */
    M2C_FIELD(((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x30)) + (arg1 * 4)), u32 *, 0xA4) = fe10_c32(arg2);
#else
    M2C_FIELD((M2C_FIELD(arg0, s32 *, 0x30) + (arg1 * 4)), s32 *, 0xA4) = arg2;
#endif
}
