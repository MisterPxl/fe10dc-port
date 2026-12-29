#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO int gameFlagNameIsSet(char *);
#else
s32 gameFlagNameIsSet();
#endif
extern u8 lbl_803792AC[0xc];

s32 menuIsActiveMapTurnEnd(void) {
    s32 temp_r3;

    temp_r3 = gameFlagNameIsSet(lbl_803792AC);
    return ((s32) (-temp_r3 | temp_r3) >> 0x1F) & 3;
}
