#include "game/names.h"
#include "game/auto/m2c_prelude.h"
extern s8 *lbl_804CB814;

s32 scriptEnemyDeadCheck(void) {
    return M2C_FIELD(lbl_804CB814, s32 *, 0xC) == 0;
}
