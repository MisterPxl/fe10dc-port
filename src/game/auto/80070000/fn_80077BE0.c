#include "game/names.h"
#include "game/auto/m2c_prelude.h"
extern s8 *lbl_804CB598;

u16 fontCurrentCellWidth(void) {
#if TARGET_PC
    return fe10_ld16((s8 *)fe10_p32(M2C_FIELD(lbl_804CB598, u32 *, 4)) + 0xC); /* host: big-endian font header */
#else
    return M2C_FIELD(M2C_FIELD(lbl_804CB598, s8 **, 4), u16 *, 0xC);
#endif
}
