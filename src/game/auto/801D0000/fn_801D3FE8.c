#include "game/names.h"
#include "game/auto/m2c_prelude.h"
extern u8 lbl_803CAB38[0x988];

void basesVisitFlagSet(void) {
    M2C_FIELD(lbl_803CAB38, s8 *, 0x9D) = 1;
}
