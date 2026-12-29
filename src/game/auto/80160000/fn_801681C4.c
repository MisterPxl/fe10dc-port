#include "game/names.h"
#include "game/auto/m2c_prelude.h"
s32 turnOrderLess(s8 *arg0, s8 *arg1) {
#if TARGET_PC   /* called by the turn-order sort with 32-bit element values (Wii addresses) */
    if ((uintptr_t)arg0 < 0x100000000ull) arg0 = (s8 *)fe10_p32((u32)(uintptr_t)arg0);
    if ((uintptr_t)arg1 < 0x100000000ull) arg1 = (s8 *)fe10_p32((u32)(uintptr_t)arg1);
#endif
    return (u32) M2C_FIELD(arg0, u32 *, 0x3AC) < (u32) M2C_FIELD(arg1, u32 *, 0x3AC);
}
