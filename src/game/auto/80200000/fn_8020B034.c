#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
void procScriptGotoState(void*, int);

void shopJumpToSavedLabel(u8 *arg0) {
    procScriptGotoState(arg0, arg0[0x5E]);
}
