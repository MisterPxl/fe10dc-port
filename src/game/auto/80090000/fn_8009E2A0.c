#include "game/names.h"
#include "game/auto/m2c_prelude.h"
extern s32 lbl_804CB700;

s32 scriptDisableSkip(void) {
    lbl_804CB700 |= 4;
    return 1;
}
