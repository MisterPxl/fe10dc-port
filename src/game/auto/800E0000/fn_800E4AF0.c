#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
void effectFadeInStart(u8 *arg0, int arg1) {
    if (arg1 < 0) {
        arg1 = 0x3C;
    }
#if TARGET_PC
    (((u8 *)fe10_p32(*(u32*)(arg0 + 0x30))))[0x12] = arg1;
#else
    (*(u8 **)(arg0 + 0x30))[0x12] = arg1;
#endif
#if TARGET_PC
    (((u8 *)fe10_p32(*(u32*)(arg0 + 0x30))))[0x11] = 0;
#else
    (*(u8 **)(arg0 + 0x30))[0x11] = 0;
#endif
#if TARGET_PC
    (((u8 *)fe10_p32(*(u32*)(arg0 + 0x30))))[0x13] = 1;
#else
    (*(u8 **)(arg0 + 0x30))[0x13] = 1;
#endif
}
