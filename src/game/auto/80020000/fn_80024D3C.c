#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
void reinforceMenuPlaceCentered(int a, s8 *p){ *(s16*)(p+0x32) = (0x1C0 - *(s16*)(p+0x36)) >> 1; }
