#include "game/names.h"
#include "game/auto/m2c_prelude.h"
M2C_UNK heapDestroyCurrent();

s32 nodeOpHeapDropBottom(s8 *arg0) {
    heapDestroyCurrent();
    M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) + 4);
    return 1;
}
