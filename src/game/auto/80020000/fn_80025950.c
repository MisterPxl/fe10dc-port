#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void actionStateSet(char *, char);
FE10_PROTO void actionOpenIntrConfirmMenu(int);
#else
M2C_UNK actionStateSet();
M2C_UNK actionOpenIntrConfirmMenu();
#endif
extern u8 lbl_803CA870[0x130];

#if TARGET_PC
void cardStatusResetActionAndForward(s8 *arg0) /* host: the running Proc* (process-script callback) */
#else
void cardStatusResetActionAndForward(s32 arg0)
#endif
{
    actionStateSet(lbl_803CA870, 1);
    actionOpenIntrConfirmMenu(arg0);
}
