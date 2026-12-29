#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO unsigned char spawnRecordItemFlags(void *, int);
#else
s32 spawnRecordItemFlags();
#endif

s32 unitHasDropItem(s32 arg0) {
    s32 var_r31;

    var_r31 = 0;
loop_1:
#if TARGET_PC
    if (spawnRecordItemFlags(fe10_i2p(arg0), var_r31) & 8)
#else
    if (spawnRecordItemFlags(arg0, var_r31) & 8)
#endif
    {
        return 1;
    }
    var_r31 += 1;
    if (var_r31 >= 7) {
        return 0;
    }
    goto loop_1;
}
