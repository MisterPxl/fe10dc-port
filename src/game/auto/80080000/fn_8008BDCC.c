#include "game/names.h"
#include "game/auto/m2c_prelude.h"
extern s32 lbl_804CB5F4;

void videoBusyFlagClear(void) {
    lbl_804CB5F4 &= 0xFEFFFFFF;
}
