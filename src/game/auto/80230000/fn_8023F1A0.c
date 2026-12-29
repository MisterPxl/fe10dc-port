#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void fileTablePreload(char *, s32);
#else
M2C_UNK fileTablePreload(s32, s32);
#endif

void filePreloadByName(
#if TARGET_PC
s8 *arg0, s32 arg1
#else
s32 arg0, s32 arg1
#endif
) {
    fileTablePreload(arg0, arg1);
}
