#include "game/names.h"
#include "game/auto/m2c_prelude.h"
extern u8 lbl_804CB5E8[0x8];

void bootHeapRecordStaticInit(void) {
    M2C_FIELD(lbl_804CB5E8, s32 *, 0) = 0;
    M2C_FIELD(lbl_804CB5E8, s32 *, 4) = 0;
}
