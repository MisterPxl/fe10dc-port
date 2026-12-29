#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
s32 helpWindowIsOpen(void*);
void* procFindByScript(void*);
void procScriptGotoState(void*, int);
extern u8 lbl_8038B160[0x508];
extern u8 lbl_8041EB20[0x128];
s32 basesMenuCancel(void) {
    if (helpWindowIsOpen(lbl_8041EB20) != 0) {
        return 0x40;
    }
    procScriptGotoState(procFindByScript(lbl_8038B160), 0x18);
    return 8;
}
