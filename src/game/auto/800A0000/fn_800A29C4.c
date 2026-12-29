#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * procCreate(void *, void *);
#else
M2C_UNK procCreate();
#endif
extern u8 lbl_80381DD0[0x18];

s32 scriptBeginMapHoldCursor(void) {
    procCreate(lbl_80381DD0, 4);
    return 0;
}
