#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void actionEnterDoorOrChestTargets(void *);
FE10_PROTO unsigned char * selectedItemSlotAddress(char *);
FE10_PROTO void actionStateSet(char *, char);
FE10_PROTO void actionDoorChestChoiceStore(char *, unsigned char *);
FE10_PROTO void keyItemOpenFlags(unsigned char *, void *);
#else
M2C_UNK actionEnterDoorOrChestTargets();
s32 * selectedItemSlotAddress();
M2C_UNK actionStateSet();
M2C_UNK actionDoorChestChoiceStore();
M2C_UNK keyItemOpenFlags();
#endif
extern u8 lbl_803CA870[0x130];

void unitKeyItemActionEnter(s32 arg0) {
    M2C_UNK sp8;

    actionStateSet(lbl_803CA870, 0xA);
#if TARGET_PC
    keyItemOpenFlags(&sp8, fe10_p32(*(u32*)selectedItemSlotAddress(lbl_803CA870)));
#else
    keyItemOpenFlags(&sp8, *selectedItemSlotAddress(lbl_803CA870));
#endif
    actionDoorChestChoiceStore(lbl_803CA870, &sp8);
#if TARGET_PC
    actionEnterDoorOrChestTargets(fe10_i2p(arg0));
#else
    actionEnterDoorOrChestTargets(arg0);
#endif
}
