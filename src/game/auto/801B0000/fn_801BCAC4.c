#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void effectRecordPreload(char *);
#else
M2C_UNK effectRecordPreload();
#endif
extern u8 lbl_8036E118[0x2c8];

void unitInfoEffectsPreload(void) {
    effectRecordPreload(lbl_8036E118);
    effectRecordPreload(lbl_8036E118 + 0xA);
    effectRecordPreload(lbl_8036E118 + 0x15);
}
