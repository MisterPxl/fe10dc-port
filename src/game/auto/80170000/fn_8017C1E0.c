#include "game/names.h"
#include "game/auto/m2c_prelude.h"
void postEffectFadeToOn(s8 *arg0, s16 arg1) {
#if TARGET_PC
    M2C_FIELD(arg0, s16 *, 0x38) = (s16) M2C_FIELD(((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x30))), u8 *, 0x26);
#else
    M2C_FIELD(arg0, s16 *, 0x38) = (s16) M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x30), u8 *, 0x26);
#endif
    M2C_FIELD(arg0, s16 *, 0x3A) = 0xFF;
    M2C_FIELD(arg0, s16 *, 0x34) = 0;
    if (arg1 < 0) {
        M2C_FIELD(arg0, s16 *, 0x36) = 0x10;
        return;
    }
    M2C_FIELD(arg0, s16 *, 0x36) = arg1;
}
