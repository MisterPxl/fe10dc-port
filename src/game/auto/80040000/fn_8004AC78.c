#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void itemSlotClear(void *);
#else
M2C_UNK itemSlotClear();
#endif
extern u8 lbl_803CAAE0[0x28];

void giveItemSlotClear(void) {
    itemSlotClear(lbl_803CAAE0);
}
