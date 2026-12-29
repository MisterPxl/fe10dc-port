#include "game/names.h"
#include "game/auto/m2c_prelude.h"
M2C_UNK aiFindCheapestTile();

#if TARGET_PC
s32 aiFindDoorKeyTile(void *p0, s32 arg1, s16 *arg2, s16 *arg3) {
    return aiFindCheapestTile(p0, 2, arg1, arg2, arg3);
}
#else
void aiFindDoorKeyTile(s32 p0, s32 arg1, s32 arg2, s32 arg3) {
    aiFindCheapestTile(p0, 2, arg1, arg2, arg3, arg1);
}
#endif
