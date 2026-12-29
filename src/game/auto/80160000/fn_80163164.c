#include "game/names.h"
#include "game/auto/m2c_prelude.h"
M2C_UNK memset();
extern u8 lbl_804183F0[0x250];

void aiControlStateStaticInit(void) {
    memset(lbl_804183F0, 0, 0x250);
}
