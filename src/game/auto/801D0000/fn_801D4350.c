#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void * procFindByScript(void *);
FE10_PROTO void procScriptGotoState(void *, int);
#else
s8 * procFindByScript();
M2C_UNK procScriptGotoState();
#endif
extern u8 lbl_8038B160[0x508];

s32 baseMenuSelectAssignExp(s32 arg0, s32 arg1) {
    s8 *t;
    t = procFindByScript(lbl_8038B160);
    M2C_FIELD(t, s32 *, 0x50) = arg1;
    procScriptGotoState(t, 0xC);
    return 4;
}

