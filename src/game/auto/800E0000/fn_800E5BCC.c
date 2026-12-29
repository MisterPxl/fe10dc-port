#include "game/names.h"
#include "game/auto/m2c_prelude.h"
extern f32 lbl_804CD8D8;

void procEffectTimerInit(s8 *arg0) {
    M2C_FIELD(arg0, f32 *, 0x50) = (f32) lbl_804CD8D8;
}
