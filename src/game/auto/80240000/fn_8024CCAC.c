#include "game/names.h"
#include "game/auto/m2c_prelude.h"
void clearRecordMarkEmpty(s8 *arg0) {
    M2C_FIELD(arg0, s8 *, 8) = -1;
}
