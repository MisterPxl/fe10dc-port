#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO int soundRequestAddByName(char *, unsigned int);
#else
M2C_UNK soundRequestAddByName();
#endif
extern u8 lbl_80366184[0xb4];

void soundGroupsLoadAll(void) {
    soundRequestAddByName(lbl_80366184 + 0x84, 0x10000);
    soundRequestAddByName(lbl_80366184 + 0x9C, 0x10000);
}
