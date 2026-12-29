#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void filePreloadByName(char *, int);
#else
M2C_UNK filePreloadByName();
#endif

void procPreLoadStep(s8 *arg0) {
    M2C_FIELD(arg0, s16 *, 0x70) = 0;
    filePreloadByName(arg0 + 0x30, M2C_FIELD(arg0, s32 *, 0x74));
}
