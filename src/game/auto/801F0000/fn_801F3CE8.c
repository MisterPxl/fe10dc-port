#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void baseTradeOpen(void *, unsigned char, char, char);
FE10_PROTO void procLockInc(void *);
#else
M2C_UNK baseTradeOpen();
M2C_UNK procLockInc();
#endif

void outfitUnitTradeOpenStep(s32 arg0, s32 arg1, s32 arg2) {
#if TARGET_PC
    baseTradeOpen(fe10_i2p(arg0), 0xCC, -1, -1);
#else
    baseTradeOpen(arg0, 0xCC, -1, -1);
#endif
#if TARGET_PC
    procLockInc(fe10_i2p(arg0));
#else
    procLockInc(arg0);
#endif
}

