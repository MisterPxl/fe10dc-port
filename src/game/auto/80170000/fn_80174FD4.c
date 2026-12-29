#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * procFindByScript(void *);
#else
s32 procFindByScript();
#endif
extern u8 lbl_80387810[0x50];

s32 aiMainSeqVsIsRunning(void) {
    return procFindByScript(lbl_80387810) != 0;
}
