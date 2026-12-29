#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO s8 * itemRecordByName(char *);
FE10_PROTO void itemSlotClear(void *);
#else
s8 * itemRecordByName();
M2C_UNK itemSlotClear();
#endif

s32 itemSlotInitByName(
#if TARGET_PC
s8 *arg0, const char *arg1
#else
s8 *arg0, s32 arg1
#endif
) {
    s8 *temp_r3;

    temp_r3 = itemRecordByName(arg1);
    if (temp_r3 == NULL) {
        return 0;
    }
    itemSlotClear(arg0);
#if TARGET_PC
    M2C_FIELD(arg0, u32 *, 0) = fe10_c32((const void*)(temp_r3));
#else
    M2C_FIELD(arg0, s8 **, 0) = temp_r3;
#endif
    M2C_FIELD(arg0, u8 *, 4) = (u8) M2C_FIELD(temp_r3, u8 *, 0x1B);
    return 1;
}
