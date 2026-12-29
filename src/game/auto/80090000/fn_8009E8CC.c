#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * scriptNodeNext(void *);
#else
s32 scriptNodeNext();
#endif

void eventCallerInit(s8 *arg0) {
    M2C_FIELD(arg0, s32 *, 0x30) = scriptNodeNext(0);
}
