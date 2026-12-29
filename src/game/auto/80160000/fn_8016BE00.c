#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO M2C_UNK aiUseItemSleep(void *, s32, void *, void *);
#else
M2C_UNK aiUseItemSleep(s32, s32, s32, s32);
#endif

void aiUseItemBerserk(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
#if TARGET_PC
    aiUseItemSleep(fe10_i2p(arg0), arg1, fe10_i2p(arg2), fe10_i2p(arg3));
#else
    aiUseItemSleep(arg0, arg1, arg2, arg3);
#endif
}
