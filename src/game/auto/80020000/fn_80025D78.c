#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * gameDataSettingsPtr(void *);
FE10_PROTO char * messageTextResolve(char *);
#else
s8 * gameDataSettingsPtr();
M2C_UNK messageTextResolve();
#endif
extern u8 lbl_803792E8[0xa];
extern u8 lbl_803792F4[0xc];
extern u8 lbl_803CAB38[0x988];

void menuHelpMapIntr(void) {
    u8 temp_r0;

    temp_r0 = M2C_FIELD(gameDataSettingsPtr(lbl_803CAB38), u8 *, 0x11);
    if ((s32) temp_r0 == 2) {
        goto block_6;
    }
    if ((s32) temp_r0 >= 2) {
        goto block_4;
    }
    if ((s32) temp_r0 >= 0) {
        goto block_5;
    }
    goto block_6;
block_4:
    if ((s32) temp_r0 >= 4) {
        goto block_6;
    }
block_5:
    messageTextResolve(lbl_803792F4);
    return;
block_6:
    messageTextResolve(lbl_803792E8);
    return;
}
