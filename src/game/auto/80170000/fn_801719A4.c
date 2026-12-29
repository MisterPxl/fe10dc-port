#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void mapRoofProcStart(void *, int);
#else
M2C_UNK mapRoofProcStart();
#endif
M2C_UNK procMapRoofKill();
s32 aiFindCheapestTile();

s32 aiFindChestTileRoofsOpen(
#if TARGET_PC
void *arg0, s32 arg1, s16 *arg2, s16 *arg3
#else
s32 arg0, s32 arg1, s32 arg2, s32 arg3
#endif
) {
    s32 temp_r31;

    mapRoofProcStart(0, 9);
    temp_r31 = aiFindCheapestTile(arg0, 1, arg1, arg2, arg3);
    procMapRoofKill();
    return temp_r31;
}
