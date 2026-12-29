#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO int epilogueNodeMatchTest(unsigned char *);
FE10_PROTO void * scriptNodeNext(void *, ...);
#else
s32 epilogueNodeMatchTest();
s8 * scriptNodeNext();
#endif
extern u8 lbl_803E50B0[0x10];

s32 epilogueNodeExists(s8 *arg0) {
    s8 *var_r31;

    M2C_FIELD(lbl_803E50B0, s8 *, 0xA) = 0;
    M2C_FIELD(lbl_803E50B0, s16 *, 6) = (s16) M2C_FIELD(arg0, s16 *, 0x1C);
    var_r31 = scriptNodeNext(NULL, lbl_803E50B0);
    goto loop_5;
block_1:
    if ((s32) M2C_FIELD(var_r31, u8 *, 0xC) != 0x14) {
        goto block_4;
    }
    if (epilogueNodeMatchTest(var_r31) == 0) {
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
