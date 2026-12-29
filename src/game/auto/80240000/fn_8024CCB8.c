#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void fn_80079210(void *);
#else
void fn_80079210(s32);
#endif

s32
#if TARGET_PC
*
#endif
saveRecordFreeDtor(
#if TARGET_PC
void *arg0, s32 arg1
#else
s32 arg0, s32 arg1
#endif
) {
    if ((arg0 != 0) && (arg1 > 0)) {
        fn_80079210(arg0);
    }
    return arg0;
}
