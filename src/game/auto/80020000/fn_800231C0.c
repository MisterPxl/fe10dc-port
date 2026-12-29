#include "game/names.h"
#include "game/auto/m2c_prelude.h"
M2C_UNK mapCursorUpdate();
M2C_UNK mapCursorAnimateAndPlace();

void mapCursorFrameUpdate(void) {
    mapCursorUpdate();
    mapCursorAnimateAndPlace();
}
