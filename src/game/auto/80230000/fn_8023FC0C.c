#include "game/names.h"
#include "game/auto/m2c_prelude.h"
M2C_UNK fileListPurgeMem2();

void fileCachePurgeMem2(void) {
    fileListPurgeMem2(-1, 0x1000);
}
