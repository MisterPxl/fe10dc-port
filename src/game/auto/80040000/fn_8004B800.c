#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO int moveSessionCantoAvailable(void *);
#else
s32 moveSessionCantoAvailable();
#endif
s32 helpWindowIsOpen();
extern u8 lbl_803CA870[0x130];
extern u8 lbl_8041EB20[0x128];

s32 actionMenuSlot20BackCode(void) {
    if (helpWindowIsOpen(lbl_8041EB20) != 0) {
        return 0x40;
    }
    if ((moveSessionCantoAvailable(lbl_803CA870) == 0) && ((s32) M2C_FIELD(lbl_803CA870, u8 *, 0x28) != 0)) {
        return 0x10;
    }
    return 9;
}
