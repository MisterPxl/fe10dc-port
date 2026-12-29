#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void * residentSymbolFind(char *);
FE10_PROTO void scriptVmSetStatus(void *);
#else
s32 residentSymbolFind();
M2C_UNK scriptVmSetStatus();
#endif

s32 scriptVmFunctionExists(
#if TARGET_PC
void *arg0, s8 *arg1
#else
s32 arg0, s32 arg1
#endif
) {
#if TARGET_PC
    void *temp_r3;
#else
    s32 temp_r3;
#endif

    scriptVmSetStatus(0);
    temp_r3 = residentSymbolFind(arg1);
    if (temp_r3 == 0) {
        scriptVmSetStatus(5);
    }
    return temp_r3 != 0;
}

