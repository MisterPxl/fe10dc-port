#include "game/names.h"
#include "game/auto/m2c_prelude.h"
s32 mapVisualizeIsUnheld();
#if TARGET_PC
FE10_PROTO void effectUpdate(void *);
FE10_PROTO void effectDraw(char *);
#else
M2C_UNK effectUpdate();
M2C_UNK effectDraw();
#endif

void procEffectTaskUpdate(s8 *arg0) {
    s32 temp_r3;
    s32 var_r0;

#if TARGET_PC
    temp_r3 = M2C_FIELD(((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x30))), s32 *, 0x18);
#else
    temp_r3 = M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x30), s32 *, 0x18);
#endif
    if (!(temp_r3 & 0x30)) {
        var_r0 = 1;
    } else if (temp_r3 & 0x10) {
        var_r0 = 0;
    } else if ((temp_r3 & 0x20) && (mapVisualizeIsUnheld() == 0)) {
        var_r0 = 0;
    } else {
        var_r0 = 1;
    }
    if (var_r0 != 0) {
        effectUpdate(arg0);
        effectDraw(arg0);
    }
}
