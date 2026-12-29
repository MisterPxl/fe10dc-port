#include "game/names.h"
#include "game/auto/m2c_prelude.h"
s32 fileNodeFlagsTest(s8 *arg0, s32 arg1) {
    return M2C_FIELD(arg0, s32 *, 0x50) & arg1;
}
