#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO int skillTableHasName(void *, void *);
#else
s32 skillTableHasName();
#endif
#if TARGET_PC
FE10_PROTO extern void *lbl_804CA4E8;
#else
extern s32 lbl_804CA4E8;
#endif

s32 unitCanUseSatoriSign(s8 *arg0) {
    s8 *temp_r3;
    s32 t;

    if (skillTableHasName(arg0 + 0x12C, lbl_804CA4E8) == 0) {
        return 0;
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0xFE) < 0x1E) {
        return 0;
    }
#if TARGET_PC
    temp_r3 = ((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0xF0)));
#else
    temp_r3 = M2C_FIELD(arg0, s8 **, 0xF0);
#endif
    if ((temp_r3 == NULL) || ((t = M2C_FIELD(temp_r3, s32 *, 0xB4)) == 0)) {
        return 0;
    }
#if TARGET_PC
    return skillTableHasName(arg0 + 0x12C, fe10_i2p(t)) == 0;
#else
    return skillTableHasName(arg0 + 0x12C, t) == 0;
#endif
}

