#include "game/names.h"
#include "game/auto/m2c_prelude.h"
extern s8 *lbl_804CB598;

s32
#if TARGET_PC
*   /* host: the font header pointer (Font.hdr, a 32-bit slot) */
#endif
fontCurrentDataGet(void) {
#if TARGET_PC
    return (s32 *)fe10_p32(M2C_FIELD(lbl_804CB598, u32 *, 4));
#else
    return M2C_FIELD(lbl_804CB598, s32 *, 4);
#endif
}
