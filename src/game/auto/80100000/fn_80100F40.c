#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void unitAnimModeApply(void *, int);
#else
M2C_UNK unitAnimModeApply();
#endif

void procMuTackleEnd(s8 *arg0) {
    M2C_UNK (*temp_r12)(s32);

    if ((s32) M2C_FIELD(arg0, u8 *, 0x54) == 0) {
#if TARGET_PC
        unitAnimModeApply(fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0x30)), -1);
#else
        unitAnimModeApply(M2C_FIELD(arg0, s32 *, 0x30), -1);
#endif
    }
    if ((s32) M2C_FIELD(arg0, u8 *, 0x55) == 0) {
#if TARGET_PC
        temp_r12 = ((M2C_UNK (*)(s32))fe10_p32(M2C_FIELD(arg0, u32 *, 0x4C)));
#else
        temp_r12 = M2C_FIELD(arg0, M2C_UNK (**)(s32), 0x4C);
#endif
        if (temp_r12 != NULL) {
            temp_r12(M2C_FIELD(arg0, s32 *, 0x50));
        }
    }
}
