#include "game/names.h"
#include "game/auto/m2c_prelude.h"
M2C_UNK fileTableAllReady();

#if TARGET_PC
s32 fileTableIsReadyThunk(void) {
    return fileTableAllReady();
}
#else
void fileTableIsReadyThunk(void) {
    fileTableAllReady();
}
#endif
