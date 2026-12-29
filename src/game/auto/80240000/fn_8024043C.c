#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO int conversationNodeRun(int);
#else
M2C_UNK conversationNodeRun();
#endif

void conversationInfoRunScriptThunk(s8 *arg0) {
    conversationNodeRun(M2C_FIELD(arg0, s32 *, 8));
}
