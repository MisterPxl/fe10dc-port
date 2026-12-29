#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO int conversationNodeFlagIsSet(int);
#else
M2C_UNK conversationNodeFlagIsSet();
#endif

void conversationInfoSeenThunk(s8 *arg0) {
    conversationNodeFlagIsSet(M2C_FIELD(arg0, s32 *, 8));
}
