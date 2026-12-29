#include "game/names.h"
#include "game/auto/m2c_prelude.h"
M2C_UNK heapDestroyCurrent();

void heapDestroyCurrentThunk(void) {
    heapDestroyCurrent();
}
