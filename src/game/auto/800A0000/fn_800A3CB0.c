#include "game/names.h"
#include "game/auto/m2c_prelude.h"
M2C_UNK pauseToggle();
extern s32 lbl_804CB700;

void tutorialListEnd(s8 *arg0) {
    pauseToggle();
    lbl_804CB700 = M2C_FIELD(arg0, s32 *, 0x6C);
}
