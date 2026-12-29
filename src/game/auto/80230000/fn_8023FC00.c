#include "game/names.h"
#include "game/auto/m2c_prelude.h"
M2C_UNK fileListPurge();

void fileCachePurgeMem1(void) {
    fileListPurge(-1, 0x1000);
}
