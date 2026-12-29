#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
void scriptVmPushWordAlt(u8 *arg0, s32 arg1) {
    s32 *t;
#if TARGET_PC
    t = ((s32 *)fe10_p32(*(u32*)(arg0 + 0x18)));
#else
    t = *(s32 **)(arg0 + 0x18);
#endif
    *t = arg1;
#if TARGET_PC
    *(u32*)(arg0 + 0x18) = fe10_c32((const void*)(t + 1));
#else
    *(s32 **)(arg0 + 0x18) = t + 1;
#endif
    arg0[0x1D] = arg0[0x1D] + 1;
}
