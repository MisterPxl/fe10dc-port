#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void procScriptGotoState(void *, int);
#else
void procScriptGotoState(int, int);
#endif

#if TARGET_PC
void warpEffectChainSignal2(s8 *a) /* host: the running Proc* (process-script callback) */
#else
void warpEffectChainSignal2(int a)
#endif
{
    procScriptGotoState(a, 2);
}
