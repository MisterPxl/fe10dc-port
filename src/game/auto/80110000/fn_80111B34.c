#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void itemSlotClear(void *);
#else
M2C_UNK itemSlotClear(s32);
#endif

s32
#if TARGET_PC
*
#endif
itemSlotClearReturnSelf(
#if TARGET_PC
void *arg0
#else
s32 arg0
#endif
) {
    itemSlotClear(arg0);
    return arg0;
}
