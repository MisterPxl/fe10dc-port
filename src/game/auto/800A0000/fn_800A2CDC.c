#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * procCreate(void *, void *);
#else
M2C_UNK procCreate();
#endif
extern u8 lbl_80381DE8[0x14];

s32 scriptTaikitk(void) {
    procCreate(lbl_80381DE8, 3);
    return 1;
}
