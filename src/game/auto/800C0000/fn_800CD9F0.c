#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void mapCursorSetTilePos(void *, float, float);
FE10_PROTO void mapLoadChapterData(char *, char *);
FE10_PROTO void hudPresetPlain(void *);
FE10_PROTO void * procFindByScript(void *);
#else
M2C_UNK mapCursorSetTilePos();
M2C_UNK mapLoadChapterData();
M2C_UNK hudPresetPlain();
s8 * procFindByScript();
#endif
M2C_UNK unitsStartModelsActiveArmies();
M2C_UNK unitsRefreshMapPositionsActiveArmies();
M2C_UNK cameraSnapFocusAndEye();
extern u8 lbl_803832E0[0x680];
extern u8 lbl_803CAB38[0x988];

void gameControllerMapStateRestore(void) {
    s8 *t;
    mapLoadChapterData(lbl_803CAB38, lbl_803CAB38 + 0x914);
    hudPresetPlain(lbl_803CAB38);
    unitsStartModelsActiveArmies();
    unitsRefreshMapPositionsActiveArmies();
    mapCursorSetTilePos(lbl_803CAB38, (f32) (s8) M2C_FIELD(lbl_803CAB38, u8 *, 0x9A), (f32) (s8) M2C_FIELD(lbl_803CAB38, u8 *, 0x9B));
    cameraSnapFocusAndEye();
    t = procFindByScript(lbl_803832E0);
    M2C_FIELD(t, s32 *, 0x60) = 0xD;
}

