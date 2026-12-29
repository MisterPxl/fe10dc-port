#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void mapPlaneSelect(void *, int);
FE10_PROTO void mapMoveCostGridBuildForClass(void *, void *);
FE10_PROTO void mapMoveCostArmyFlagsSet(void *, unsigned char *);
#else
M2C_UNK mapPlaneSelect();
M2C_UNK mapMoveCostGridBuildForClass();
M2C_UNK mapMoveCostArmyFlagsSet();
#endif
void mapMoveRangeFloodFill(u8*, s32, s32, s32);
extern u8 lbl_803EC898[0x15867];

void aiBuildMoveRangeFromTile(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    mapPlaneSelect(lbl_803EC898, arg3);
#if TARGET_PC
    mapMoveCostGridBuildForClass(lbl_803EC898, fe10_i2p(arg2));
#else
    mapMoveCostGridBuildForClass(lbl_803EC898, arg2);
#endif
    mapMoveCostArmyFlagsSet(lbl_803EC898, 0);
    mapMoveRangeFloodFill(lbl_803EC898, (s8) arg0, (s8) arg1, (u16) arg4);
}

