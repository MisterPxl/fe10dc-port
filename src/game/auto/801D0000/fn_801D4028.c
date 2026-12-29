#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void mapCursorSetTilePos(void *, float, float);
FE10_PROTO void hudPresetPlain(void *);
#else
M2C_UNK mapCursorSetTilePos();
M2C_UNK hudPresetPlain();
#endif
M2C_UNK unitsStartModelsActiveArmies();
M2C_UNK unitsRefreshMapPositionsActiveArmies();
M2C_UNK cameraSnapFocusAndEye();
extern u8 lbl_803CAB38[0x988];

void basesMapRestore(void) {
    hudPresetPlain(lbl_803CAB38);
    unitsStartModelsActiveArmies();
    unitsRefreshMapPositionsActiveArmies();
    mapCursorSetTilePos(lbl_803CAB38, (f32) (s8) M2C_FIELD(lbl_803CAB38, u8 *, 0x9A), (f32) (s8) M2C_FIELD(lbl_803CAB38, u8 *, 0x9B));
    cameraSnapFocusAndEye();
}
