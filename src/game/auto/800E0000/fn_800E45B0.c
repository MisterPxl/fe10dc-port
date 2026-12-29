#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void * nodeTableFirstResultForScript(void*, void*, void*); extern u8 effectTaskMatchIdFilter[0x1c]; extern u8 lbl_80384278[0x50];
#else
s32 nodeTableFirstResultForScript(void*, void*, void*); extern u8 effectTaskMatchIdFilter[0x1c]; extern u8 lbl_80384278[0x50];
#endif
s32
#if TARGET_PC
*
#endif
effectTaskFindById(s32 a){ u16 sp8 = a; if ((u16)a == 0) return 0; return nodeTableFirstResultForScript(lbl_80384278, effectTaskMatchIdFilter, &sp8); }
