#include "game/names.h"
#include "game/auto/m2c_prelude.h"
s8 *effectTaskNotKeptFilter(s8 *arg0) {
#if TARGET_PC
    if (M2C_FIELD(((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x30))), s32 *, 0x18) & 0x08000000)
#else
    if (M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x30), s32 *, 0x18) & 0x08000000)
#endif
    {
        return NULL;
    }
    return arg0;
}
