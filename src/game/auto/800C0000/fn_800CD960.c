#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void gameDataPlayTimeAccumulate(void *);
#else
M2C_UNK gameDataPlayTimeAccumulate();
#endif
extern u8 lbl_803CAB38[0x988];

void gameControllerPlayTimeAccumulate(void) {
    gameDataPlayTimeAccumulate(lbl_803CAB38);
}
