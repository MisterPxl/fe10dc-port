#include "game/names.h"
#include "game/auto/m2c_prelude.h"
s32 conversationNodeCount();
#if TARGET_PC
FE10_PROTO int conversationNodeFlagIsSet(int);
FE10_PROTO int conversationNodeRun(int);
#else
s32 conversationNodeFlagIsSet();
s32 conversationNodeRun();
#endif

s32 conversationAnyAvailable(void) {
    s32 temp_r31;
    s32 var_r30;

    temp_r31 = conversationNodeCount();
    var_r30 = 0;
    goto loop_5;
block_1:
    if (conversationNodeRun(var_r30) == 0) {
        goto block_4;
    }
    if (conversationNodeFlagIsSet(var_r30) != 0) {
        goto block_4;
    }
    return 1;
block_4:
    var_r30 += 1;
loop_5:
    if (var_r30 < temp_r31) {
        goto block_1;
    }
    return 0;
}
