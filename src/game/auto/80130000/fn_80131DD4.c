#include "game/names.h"
#include "game/auto/m2c_prelude.h"
extern u8 lbl_80413510[0x6d8];

void mapCursorPlacedSet(s8 arg0) {
    M2C_FIELD(lbl_80413510, s8 *, 0x6D4) = arg0;
}
