#include "game/names.h"
#include "game/auto/m2c_prelude.h"
s32 conversationInfoSeenFlagName(s8 *arg0) {
#if TARGET_PC
    return (s32)fe10_ld32((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0xC)) + 0xC);   /* CONV_INFO_DATA record: big-endian */
#else
    return M2C_FIELD(M2C_FIELD(arg0, s8 **, 0xC), s32 *, 0xC);
#endif
}
