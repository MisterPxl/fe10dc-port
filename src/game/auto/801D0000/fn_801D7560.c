#include "game/names.h"
#include "game/auto/m2c_prelude.h"
M2C_UNK panelBorderDraw(s16, s16, s16, s16, s32);

void panelBorderDrawThunk(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4) {
    panelBorderDraw(arg0, arg1, arg2, arg3, arg4);
}
