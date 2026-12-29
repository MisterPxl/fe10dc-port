#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * procFindByScript(void *);
#else
s32 procFindByScript();
#endif
extern u8 lbl_8038A8A8[0xe8];

s32 xinfoProcActiveCheck(void) {
    return procFindByScript(lbl_8038A8A8) != 0;
}
