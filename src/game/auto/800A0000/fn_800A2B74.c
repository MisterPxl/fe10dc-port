#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void fileEntryRelease(char *);
#else
M2C_UNK fileEntryRelease(s32);
#endif

s32 scriptArcFree(s32 arg0) {
#if TARGET_PC
    fileEntryRelease(fe10_i2p(arg0));
#else
    fileEntryRelease(arg0);
#endif
    return 1;
}
