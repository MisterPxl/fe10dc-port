#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void nodeTableUnblockByScript(void *);
#else
M2C_UNK nodeTableUnblockByScript();
#endif
extern u8 lbl_80381DD0[0x18];

s32 scriptEndMapHoldCursor(void) {
    nodeTableUnblockByScript(lbl_80381DD0);
    return 0;
}
