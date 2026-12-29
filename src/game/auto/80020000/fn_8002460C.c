#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * procFindByScript(void *);
#else
s32 procFindByScript();
#endif
extern u8 lbl_803789A0[0x170];

s32 reinforceProcIsRunning(void) {
    return procFindByScript(lbl_803789A0) != 0;
}
