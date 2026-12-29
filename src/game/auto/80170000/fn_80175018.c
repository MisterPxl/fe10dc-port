#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * procFindByScript(void *);
#else
s32 procFindByScript();
#endif
extern u8 lbl_80387860[0x18];

s32 aiTwiceMoveSeqVsIsRunning(void) {
    return procFindByScript(lbl_80387860) != 0;
}
