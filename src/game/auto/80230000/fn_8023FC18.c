#include "game/names.h"
#include "game/auto/m2c_prelude.h"
M2C_UNK fileListPurge();

void fileCachePurgeGroup(s8 arg0) {
    fileListPurge(arg0, 0x1000);
}
