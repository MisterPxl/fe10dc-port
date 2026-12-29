#include "game/names.h"
#include "game/auto/m2c_prelude.h"
M2C_UNK bgmMuteFlagClear();
extern s32 lbl_804CB2D0;

void cueClear(void) {
    bgmMuteFlagClear();
    lbl_804CB2D0 = 0;
}
