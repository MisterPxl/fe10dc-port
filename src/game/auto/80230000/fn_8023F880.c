#include "game/names.h"
#include "game/auto/m2c_prelude.h"
s8 * fileTableFindByName(void *);

s32 fileTableIsReady(void *arg0) {
    s8 *temp_r3;

    temp_r3 = fileTableFindByName(arg0);
    if (temp_r3 == NULL) {
        return 1;
    }
    return ((u32) M2C_FIELD(temp_r3, u32 *, 0x50) >> 0x15U) & 1;
}
