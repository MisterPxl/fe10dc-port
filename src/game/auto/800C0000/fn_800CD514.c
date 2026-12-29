#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
u8 *procFindByScript(void*);
void procScriptGotoState(void*, int);
extern u8 lbl_803832E0[0x680];
void gameControllerRunStep60(void) {
    u8 *p = procFindByScript(lbl_803832E0);
    procScriptGotoState(p, (u8) *(u32 *)(p + 0x60));
}
