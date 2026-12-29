#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO s32 fn_8031DF54(void *);
#else
s32 fn_8031DF54();
#endif

s32 mutexObjectTryLock(
#if TARGET_PC
s8 *arg0   /* this (host pointer) */
#else
s32 arg0
#endif
) {
    return fn_8031DF54(arg0 + 4) != 0;
}
