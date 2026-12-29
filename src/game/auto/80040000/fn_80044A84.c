#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void mapLoadChapterData(char *, char *);
FE10_PROTO void hudPresetPlain(void *);
#else
M2C_UNK mapLoadChapterData();
M2C_UNK hudPresetPlain();
#endif
s32 heapArenaFreeSize();
#if TARGET_PC
FE10_PROTO int heapCreate(char *, unsigned int);
#else
M2C_UNK heapCreate();
#endif
M2C_UNK heapDestroyCurrent();
#if TARGET_PC
FE10_PROTO void heapSelectByName(char *);
#else
M2C_UNK heapSelectByName();
#endif
M2C_UNK unitsLoadModelsActiveArmies();
M2C_UNK unitsStartModelsActiveArmies();
M2C_UNK unitsRefreshMapPositionsActiveArmies();
extern u8 lbl_80361684[0xbc];
extern u8 lbl_803CAB38[0x988];

void mapFileHeapRebuildAndHud(void) {
    heapDestroyCurrent();
    heapCreate(lbl_80361684 + 0x8B, heapArenaFreeSize());
    heapSelectByName(lbl_80361684 + 0x59);
    unitsLoadModelsActiveArmies();
    mapLoadChapterData(lbl_803CAB38, 0);
    hudPresetPlain(lbl_803CAB38);
    unitsStartModelsActiveArmies();
    unitsRefreshMapPositionsActiveArmies();
}
