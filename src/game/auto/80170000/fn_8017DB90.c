#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void mapCursorSetTilePos(void *, float, float);
FE10_PROTO void * spriteCreateActive(void *, void *);
#else
M2C_UNK mapCursorSetTilePos();
s8 * spriteCreateActive();
#endif
extern u8 lbl_80387BD0[0x18];
extern u8 lbl_803CAB38[0x988];

void procFocusSpawn(
#if TARGET_PC
s32 arg0, s32 arg1, s8 arg2, s32 arg3, void *arg4
#else
s32 arg0, s32 arg1, s8 arg2, s32 arg3, s32 arg4
#endif
) {
    s8 *temp_r3;

    mapCursorSetTilePos(lbl_803CAB38, (f32) arg0, (f32) arg1);
    temp_r3 = spriteCreateActive(lbl_80387BD0, arg4);
    M2C_FIELD(temp_r3, s32 *, 0x30) = arg3;
    M2C_FIELD(temp_r3, s8 *, 0x34) = arg2;
}
