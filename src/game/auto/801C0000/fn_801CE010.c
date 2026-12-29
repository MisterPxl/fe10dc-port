#include "game/names.h"
#include "game/auto/m2c_prelude.h"
s32 effectNameBannerPushOthers(s8 *arg0, s8 *arg1) {
#if TARGET_PC
    if (((u16) M2C_FIELD(((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x30))), u16 *, 4) == 4) && (arg0 != arg1) && ((s16) M2C_FIELD(arg0, s16 *, 0x3A) == (s16) M2C_FIELD(arg1, s16 *, 0x3A)))
#else
    if (((u16) M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x30), u16 *, 4) == 4) && (arg0 != arg1) && ((s16) M2C_FIELD(arg0, s16 *, 0x3A) == (s16) M2C_FIELD(arg1, s16 *, 0x3A)))
#endif
    {
        if ((s32) M2C_FIELD(arg0, u8 *, 0x3E) != 0) {
            M2C_FIELD(arg0, s16 *, 0x36) = (s16) (M2C_FIELD(arg0, s16 *, 0x36) - 1);
        } else {
            M2C_FIELD(arg0, s16 *, 0x36) = (s16) (M2C_FIELD(arg0, s16 *, 0x36) + 1);
        }
    }
    return 0;
}
