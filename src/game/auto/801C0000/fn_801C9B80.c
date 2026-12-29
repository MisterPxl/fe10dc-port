#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void actionEnterDoorOrChestTargets(void *);
FE10_PROTO void actionDoorChestChoiceStore(char *, unsigned char *);
#else
M2C_UNK actionEnterDoorOrChestTargets();
M2C_UNK actionDoorChestChoiceStore();
#endif
extern u8 lbl_803CA870[0x130];

void itemUnlockActionEnter(s32 arg0) {
    s8 sp8;

    sp8 = 0x43;
    actionDoorChestChoiceStore(lbl_803CA870, &sp8);
#if TARGET_PC
    actionEnterDoorOrChestTargets(fe10_i2p(arg0));
#else
    actionEnterDoorOrChestTargets(arg0);
#endif
}
