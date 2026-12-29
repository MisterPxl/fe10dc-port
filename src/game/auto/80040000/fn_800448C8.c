#include "game/names.h"
#include "game/auto/m2c_prelude.h"
s32 heapArenaFreeSize();
#if TARGET_PC
FE10_PROTO int heapCreate(char *, unsigned int);
FE10_PROTO void heapSelectByName(char *);
#else
M2C_UNK heapCreate();
M2C_UNK heapSelectByName();
#endif
M2C_UNK unitsLoadModelsActiveArmies();
extern u8 lbl_80361684[0xbc];

void mapFileHeapCreateAndLoadModels(void) {
    heapCreate(lbl_80361684 + 0x8B, heapArenaFreeSize());
    heapSelectByName(lbl_80361684 + 0x59);
    unitsLoadModelsActiveArmies();
}
