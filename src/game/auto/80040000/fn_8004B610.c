#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void actionStateSet(char *, char);
FE10_PROTO void dialogueOpenHideCtrlInfo(void *, void *);
#else
M2C_UNK actionStateSet();
M2C_UNK dialogueOpenHideCtrlInfo(s32, s32);
#endif
extern u8 lbl_803CA870[0x130];

void sideTripAskSlot14CloseSetAction(s32 arg0, s32 arg1) {
#if TARGET_PC
    dialogueOpenHideCtrlInfo(fe10_i2p(arg0), fe10_i2p(arg1));
#else
    dialogueOpenHideCtrlInfo(arg0, arg1);
#endif
    actionStateSet(lbl_803CA870, 0xF);
}
