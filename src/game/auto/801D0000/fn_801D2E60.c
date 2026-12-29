#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void procHoldCountInc(void *);
FE10_PROTO void * rectNodeFindByName(char *);
#else
void procHoldCountInc(s32);
s32 rectNodeFindByName(s32);
#endif
void procLockInc(void*);
void dictionaryStartChartView(void*);
void procBaseRelationChartMode1EnterHold(u8 *arg0) {
    s32 v;
#if TARGET_PC
    procHoldCountInc(fe10_i2p(*(s32*)(arg0 + 0x4C)));
#else
    procHoldCountInc(*(s32*)(arg0 + 0x4C));
#endif
    v = *(s32*)(arg0 + 0x40);
    if (v != 0) {
#if TARGET_PC
        v = rectNodeFindByName(fe10_i2p(v));
#else
        v = rectNodeFindByName(v);
#endif
#if TARGET_PC
        procHoldCountInc(fe10_i2p(v));
#else
        procHoldCountInc(v);
#endif
    }
    procLockInc(arg0);
    dictionaryStartChartView(arg0);
}
