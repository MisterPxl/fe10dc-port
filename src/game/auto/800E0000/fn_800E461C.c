#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
void nodeTableFirstResultForScript(void*, void*, void*); extern u8 effectTaskClearIdIfMatch[0x24]; extern u8 lbl_80384278[0x50];
void muEffectIdClear(s32 a){ u16 sp8 = a; if ((u16)a != 0) nodeTableFirstResultForScript(lbl_80384278, effectTaskClearIdIfMatch, &sp8); }
