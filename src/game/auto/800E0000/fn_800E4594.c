#include "game/names.h"
#include "game/auto/m2c_prelude.h"
s8 *effectTaskMatchIdFilter(s8 *arg0, u16 *arg1) {
#if TARGET_PC
    if ((u16) *arg1 != (u16) M2C_FIELD(((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x30))), u16 *, 4))
#else
    if ((u16) *arg1 != (u16) M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x30), u16 *, 4))
#endif
    {
        return NULL;
    }
    return arg0;
}
