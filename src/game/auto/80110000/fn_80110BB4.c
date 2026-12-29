#include "game/names.h"
#include "game/auto/m2c_prelude.h"
M2C_UNK itemSlotClear(void *);

s32 itemSlotInit(s8 *arg0, s8 *arg1) {
    itemSlotClear(arg0);
#if TARGET_PC
    M2C_FIELD(arg0, u32 *, 0) = fe10_c32((const void*)(arg1));
#else
    M2C_FIELD(arg0, s8 **, 0) = arg1;
#endif
    M2C_FIELD(arg0, u8 *, 4) = (u8) M2C_FIELD(arg1, u8 *, 0x1B);
    return 1;
}
