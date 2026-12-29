#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void procChildCountDec(void *);
#else
M2C_UNK procChildCountDec();
#endif

void basesSubmenuHoldDec(s8 *arg0) {
#if TARGET_PC
    procChildCountDec(fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0x50)));
#else
    procChildCountDec(M2C_FIELD(arg0, s32 *, 0x50));
#endif
}
