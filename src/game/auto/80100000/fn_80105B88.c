#include "game/names.h"
#include "game/auto/m2c_prelude.h"
s32 saveFileHeaderCheck(s8 *arg0) {
#if TARGET_PC   /* Path of Radiance's save header (card data): big-endian */
    return fe10_ld32(arg0 + 0x40) == 0x4645384AU && fe10_ld32(arg0 + 0x44) == 0x20050201;
#else
    if ((u32) (M2C_FIELD(arg0, s32 *, 0x40) + 0xB9BB0000) != 0x384AU) {
        return 0;
    }
    return M2C_FIELD(arg0, s32 *, 0x44) == 0x20050201;
#endif
}
