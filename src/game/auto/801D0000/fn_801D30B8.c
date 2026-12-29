#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void procHoldCountInc(void *); FE10_PROTO void * rectNodeFindByName(char *); void procLockInc(s8*);
#else
void procHoldCountInc(s32); s32 rectNodeFindByName(s32); void procLockInc(s8*);
#endif
void procBaseRectEnterHold(s8 *p){ s32 t; procHoldCountInc(FE10_I2P(*(s32*)(p+0x4C))); t = *(s32*)(p+0x40); if (t != 0) { procHoldCountInc(rectNodeFindByName(FE10_I2P(t))); } procLockInc(p); }
