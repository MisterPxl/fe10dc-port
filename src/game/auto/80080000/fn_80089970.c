#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO s32 fileTableIsReadyThunk(void);
#else
s32 fileTableIsReadyThunk();
#endif

s32 nodeOpWaitFilesReady(s8 *arg0) {
    if (fileTableIsReadyThunk() == 0) {
        return 0;
    }
    M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) + 4);
    return 1;
}
