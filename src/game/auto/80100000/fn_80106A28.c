#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void gameHeapFree(void *);
#else
M2C_UNK gameHeapFree();
#endif

#if TARGET_PC
/* host: arg0 is the bank object lbl_804CB778, whose first word rP fn_80105B04.cpp keeps as a
   host pointer (8 bytes) */
void saveBufferFree(void **arg0)
#else
void saveBufferFree(s32 *arg0)
#endif
{
#if TARGET_PC
    void *temp_r0;
#else
    s32 temp_r0;
#endif

    temp_r0 = *arg0;
    if (temp_r0 != 0) {
        gameHeapFree(temp_r0);
        *arg0 = 0;
    }
}
