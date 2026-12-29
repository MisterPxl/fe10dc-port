#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void effectAimAtPair(void *, void *, void *);
#else
void effectAimAtPair(int, s32, s32);
#endif
void effectAimBetweenUnitRecords(
#if TARGET_PC
void *a, s8 *p, s8 *q
#else
int a, s8 *p, s8 *q
#endif
#if TARGET_PC
){ effectAimAtPair(a, fe10_i2p(*(s32*)(p+0x3F0)), fe10_i2p(*(s32*)(q+0x3F0))); }
#else
){ effectAimAtPair(a, *(s32*)(p+0x3F0), *(s32*)(q+0x3F0)); }
#endif
