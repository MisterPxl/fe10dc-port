#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO s32 streamReadU32Be(void *);
#else
s32 streamReadU32Be(s32);
#endif

s32 streamReadU32IntoOut(s32 arg0, s32 *arg1) {
#if TARGET_PC
    *arg1 = streamReadU32Be(fe10_i2p(arg0));
#else
    *arg1 = streamReadU32Be(arg0);
#endif
    return arg0;
}
