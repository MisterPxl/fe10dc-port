#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO int aiFindEventMoveTileForKey(void *, unsigned int, unsigned int, short *, short *);
#else
M2C_UNK aiFindEventMoveTileForKey();
#endif

#if TARGET_PC
s32 aiFindEventMoveTileForDefaultKey(void *arg0, s32 arg1, s16 *arg2, s16 *arg3) {
    return aiFindEventMoveTileForKey(arg0, arg1, 0x2D, arg2, arg3);
}
#else
void aiFindEventMoveTileForDefaultKey(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    aiFindEventMoveTileForKey(arg0, arg1, 0x2D, arg2, arg3);
}
#endif

