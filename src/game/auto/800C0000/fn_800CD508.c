#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
void procScriptGotoState(void*, u8);
void gameControllerSendWord60(s32 *p) { procScriptGotoState(p, p[0x18]); }
