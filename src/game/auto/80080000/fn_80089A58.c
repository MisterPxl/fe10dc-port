#include "game/names.h"
#include "game/auto/m2c_prelude.h"
M2C_UNK fileCachePurgeMem1();
M2C_UNK fileCachePurgeMem2();

s32 nodeOpPurgeFileCaches(s8 *arg0) {
    fileCachePurgeMem1();
    fileCachePurgeMem2();
    M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) + 4);
    return 1;
}
