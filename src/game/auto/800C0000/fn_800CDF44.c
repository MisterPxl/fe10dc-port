#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * procCreate(void *, void *);
#else
M2C_UNK procCreate();
#endif
extern u8 lbl_803832E0[0x680];

void procGameControllerSpawn(void) {
    procCreate(lbl_803832E0, 3);
}
