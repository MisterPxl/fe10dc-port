#include "game/names.h"
#include "game/auto/m2c_prelude.h"
extern s8 *lbl_804CB598;

s32 fontCurrentLineAdvance(void) {
    s8 *temp_r4;

#if TARGET_PC
    temp_r4 = ((s8 *)fe10_p32(M2C_FIELD(lbl_804CB598, u32 *, 4)));
    /* host: the font header (Fonts/*.cms) is big-endian disc data */
    return fe10_ld16(temp_r4 + 8) + fe10_ld16(temp_r4 + 0xA);
#else
    temp_r4 = M2C_FIELD(lbl_804CB598, s8 **, 4);
    return M2C_FIELD(temp_r4, u16 *, 8) + M2C_FIELD(temp_r4, u16 *, 0xA);
#endif
}
