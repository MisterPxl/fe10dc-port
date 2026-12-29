#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void phaseAdvance(void *);
#else
M2C_UNK phaseAdvance();
#endif
extern u8 lbl_803CAB38[0x988];

void phaseEndAdvanceToNextArmy(void) {
    phaseAdvance(lbl_803CAB38);
}
