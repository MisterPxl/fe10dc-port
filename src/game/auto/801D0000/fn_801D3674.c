#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void nodeUnblock(void *);
FE10_PROTO void procHoldCountDec(void *);
FE10_PROTO void procLockDec(void *);
#else
M2C_UNK nodeUnblock();
M2C_UNK procHoldCountDec();
M2C_UNK procLockDec();
#endif
#if TARGET_PC
FE10_PROTO void fe10_scripts_screen(int screen, int open, const char* label);
#endif

void procBaseItemShopLeaveRelease(s8 *arg0) {
#if TARGET_PC
    fe10_scripts_screen(2, 0, 0); /* weapon shop closed */
#endif
#if TARGET_PC
    procHoldCountDec(fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0x4C)));
#else
    procHoldCountDec(M2C_FIELD(arg0, s32 *, 0x4C));
#endif
    procLockDec(arg0);
    nodeUnblock(arg0);
}
