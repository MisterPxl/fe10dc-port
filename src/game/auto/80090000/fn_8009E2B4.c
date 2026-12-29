#include "game/names.h"
#include "game/auto/m2c_prelude.h"
extern s32 lbl_804CB700;

s32 scriptEnableSkip(void) {
    lbl_804CB700 &= 0xFFFFFFFB;
    return 1;
}
