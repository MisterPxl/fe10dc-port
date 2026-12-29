#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO int kind18NodeMatchTest(unsigned char *);
FE10_PROTO void * scriptNodeNext(void *);
#else
s32 kind18NodeMatchTest();
s8 * scriptNodeNext();
#endif

s32 kind18NodeExists(void) {
    s8 *var_r31;

    var_r31 = scriptNodeNext(NULL);
    goto loop_5;
block_1:
    if ((s32) M2C_FIELD(var_r31, u8 *, 0xC) != 0x12) {
        goto block_4;
    }
    if (kind18NodeMatchTest(var_r31) == 0) {
        goto block_4;
    }
    return 1;
block_4:
    var_r31 = scriptNodeNext(var_r31);
loop_5:
    if (var_r31 != NULL) {
        goto block_1;
    }
    return 0;
}
