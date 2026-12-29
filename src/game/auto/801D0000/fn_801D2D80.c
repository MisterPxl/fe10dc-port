#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void procChildCountInc(void *);
#else
M2C_UNK procChildCountInc();
#endif

void basesSubmenuHoldInc(s8 *arg0) {
#if TARGET_PC
    procChildCountInc(fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0x50)));
#else
    procChildCountInc(M2C_FIELD(arg0, s32 *, 0x50));
#endif
}
