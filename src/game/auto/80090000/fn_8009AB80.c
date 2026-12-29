#include "game/names.h"
#include "game/auto/m2c_prelude.h"
extern u8 lbl_803CAB38[0x988];

s16 scriptGetNumDiedBrothers(void) {
    return M2C_FIELD(lbl_803CAB38, s16 *, 0xC6);
}
