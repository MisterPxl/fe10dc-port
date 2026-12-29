#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void fn_8031DD44(void *);
#else
M2C_UNK fn_8031DD44();
#endif

void mutexObjectLock(
#if TARGET_PC
s8 *arg0   /* this (host pointer) */
#else
s32 arg0
#endif
) {
    fn_8031DD44(arg0 + 4);
}
