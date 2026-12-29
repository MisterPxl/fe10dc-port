#include "game/names.h"
#include "game/auto/m2c_prelude.h"
M2C_UNK mapVisualizeHoldDrop();
#if TARGET_PC
FE10_PROTO void nodeDestroy(void *);
FE10_PROTO void * procFindByScript(void *);
#else
M2C_UNK nodeDestroy();
s32 procFindByScript();
#endif
extern u8 lbl_8038B160[0x508];

void basesProcDestroy(void) {
    s32 temp_r3;

    temp_r3 = procFindByScript(lbl_8038B160);
    if (temp_r3 != 0) {
        mapVisualizeHoldDrop();
#if TARGET_PC
        nodeDestroy(fe10_i2p(temp_r3));
#else
        nodeDestroy(temp_r3);
#endif
    }
}
