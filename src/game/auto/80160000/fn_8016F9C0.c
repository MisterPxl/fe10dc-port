#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void aiBuildMoveRangeOwnArmy(void *, int, int);
FE10_PROTO void aiMoveTowardTileScoredFlood(void *, int, int, unsigned char, unsigned int, int, unsigned char, int);
#else
M2C_UNK aiBuildMoveRangeOwnArmy();
M2C_UNK aiMoveTowardTileScoredFlood();
#endif

void aiFillAndMoveTowardFlood(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
#if TARGET_PC
    aiBuildMoveRangeOwnArmy(fe10_i2p(arg0), 6, arg7);
#else
    aiBuildMoveRangeOwnArmy(arg0, 6, arg7);
#endif
#if TARGET_PC
    aiMoveTowardTileScoredFlood(fe10_i2p(arg0), arg1, arg2, arg3, arg4, arg5, arg6, arg7);
#else
    aiMoveTowardTileScoredFlood(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
#endif
}
