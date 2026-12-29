#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void actionStateSet(char *, char);
#else
M2C_UNK actionStateSet();
#endif
extern u8 lbl_803CA870[0x130];

s32 menuSelectChooseReinforcements(void) {
    actionStateSet(lbl_803CA870, 0x80);
    return 5;
}
