#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * residentFileLoadLinked(void *);
#else
M2C_UNK residentFileLoadLinked(s32);
#endif

s32 scriptArcLoad(s32 arg0) {
#if TARGET_PC
    residentFileLoadLinked(fe10_i2p(arg0));
#else
    residentFileLoadLinked(arg0);
#endif
    return 1;
}
