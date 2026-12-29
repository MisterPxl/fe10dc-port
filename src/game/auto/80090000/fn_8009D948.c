#include "game/names.h"
#include "game/auto/m2c_prelude.h"
s32
#if TARGET_PC
*
#endif
scriptNodeStringAt(s8 *arg0, s32 arg1) {
#if TARGET_PC
    return (s8 *)fe10_p32(M2C_FIELD(((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 8))), u32 *, 0x24)) + arg1;
#else
    return M2C_FIELD(M2C_FIELD(arg0, s8 **, 8), s32 *, 0x24) + arg1;
#endif
}
