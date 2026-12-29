#include "game/names.h"
#include "game/auto/m2c_prelude.h"
extern s32 lbl_804CB700;

void tutorialSkipFlagClear(void) {
    lbl_804CB700 &= 0xFFFFFF7F;
}
