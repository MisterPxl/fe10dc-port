#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void chapterZeroReset(void *);
#else
M2C_UNK chapterZeroReset();
#endif
extern u8 lbl_803CAB38[0x988];

s32 scriptBmsini(void) {
    chapterZeroReset(lbl_803CAB38);
    return 1;
}
