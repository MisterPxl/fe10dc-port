#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void effectRecordPreload(char *);
#else
M2C_UNK effectRecordPreload();
#endif
extern u8 lbl_8036EA00[0x40];

void effectHandPowderPreload(void) {
    effectRecordPreload(lbl_8036EA00 + 7);
}
