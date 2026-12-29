#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO int gameFlagNameIsSet(char *);
#else
s32 gameFlagNameIsSet();
#endif
extern u8 lbl_80379348[0x10];

s32 menuIsActiveMapUnits(void) {
    s32 temp_r3;

    temp_r3 = gameFlagNameIsSet(lbl_80379348);
    return ((s32) (-temp_r3 | temp_r3) >> 0x1F) & 3;
}
