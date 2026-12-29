#include "game/names.h"
#include "game/auto/m2c_prelude.h"
M2C_UNK sysMessWinRequestClose();

void cardStatusMessageCloseFadeOut(s8 *arg0) {
    sysMessWinRequestClose();
    M2C_FIELD(arg0, s16 *, 0x3A) = -0x20;
}
