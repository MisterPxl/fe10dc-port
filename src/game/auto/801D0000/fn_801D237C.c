#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void * rectNodeFindByName(char *);
FE10_PROTO void procHoldCountInc(void *);
#else
int rectNodeFindByName(int);
void procHoldCountInc(int);
#endif
void basesBackdropHold(u8 *arg0) {
    s32 v = *(s32*)(arg0 + 0x40);
    if (v != 0) {
#if TARGET_PC
        procHoldCountInc(rectNodeFindByName(fe10_i2p(v)));
#else
        procHoldCountInc(rectNodeFindByName(v));
#endif
    }
}
