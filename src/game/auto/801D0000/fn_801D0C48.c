#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
void scriptVmPushWord(
#if TARGET_PC
s8 *arg0, void *arg1
#else
s8 *arg0, s32 arg1
#endif
) {
#if TARGET_PC
    s32 *t = ((s32 *)fe10_p32(*(u32*)(arg0 + 0x18)));
#else
    s32 *t = *(s32 **)(arg0 + 0x18);
#endif
    *t = arg1;
#if TARGET_PC
    *(u32*)(arg0 + 0x18) = fe10_c32((const void*)(t + 1));
#else
    *(s32 **)(arg0 + 0x18) = t + 1;
#endif
    *(u8 *)(arg0 + 0x1D) = *(u8 *)(arg0 + 0x1D) + 1;
}
