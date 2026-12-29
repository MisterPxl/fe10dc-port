#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void procScriptGotoState(void *, int);
#else
void procScriptGotoState(int, int);
#endif

void trailProcStop(
#if TARGET_PC
void *a
#else
int a
#endif
) {
    procScriptGotoState(a, 0x63);
}
