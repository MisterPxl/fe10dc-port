#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void procScriptGotoState(void *, u8);
#else
void procScriptGotoState(int, u8);
#endif
extern u8 lbl_804CB630;

#if TARGET_PC
void tutorialProcGotoSavedState(s8 *a) /* host: the running Proc* (process-script callback) */
#else
void tutorialProcGotoSavedState(int a)
#endif
{
    procScriptGotoState(a, lbl_804CB630);
}
