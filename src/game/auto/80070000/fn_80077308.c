#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void fn_8031DE20(void *);
#else
M2C_UNK fn_8031DE20();
#endif

void mutexObjectUnlock(
#if TARGET_PC
s8 *arg0   /* this (host pointer) */
#else
s32 arg0
#endif
) {
    fn_8031DE20(arg0 + 4);
}
