#include "game/names.h"
#include "game/auto/m2c_prelude.h"
void eventFinishSlot(s8 *arg0) {
#if TARGET_PC
    M2C_FIELD(((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x800))), s16 *, 2) = (s16) (M2C_FIELD(arg0, s16 *, 0) - M2C_FIELD(arg0, s16 *, 2));
#else
    M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x800), s16 *, 2) = (s16) (M2C_FIELD(arg0, s16 *, 0) - M2C_FIELD(arg0, s16 *, 2));
#endif
#if TARGET_PC
    M2C_FIELD(arg0, u32 *, 0x800) = fe10_c32((const void*)(NULL));
#else
    M2C_FIELD(arg0, s8 **, 0x800) = NULL;
#endif
}
