#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void taskRootUpdate(int);
void fe10_idle_pass(void);   /* port/rvl-extra/os_rvl.cpp: FE10_FAST may skip ahead once per pass */
#else
M2C_UNK taskRootUpdate();
#endif

void taskRootIdleFunction(void) {
loop_1:
    taskRootUpdate(9);
#if TARGET_PC
    fe10_idle_pass();
#endif
    goto loop_1;
}
