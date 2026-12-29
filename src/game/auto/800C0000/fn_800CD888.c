#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void actionStateSet(char *, char);
FE10_PROTO void * menuObjectSpawn(char *, void *);
#else
M2C_UNK actionStateSet();
M2C_UNK menuObjectSpawn();
#endif
extern u8 lbl_80366184[0xb4];
extern u8 lbl_803CA870[0x130];

#if TARGET_PC
void sideTripAskStep(s8 *arg0) /* host: the running Proc* (process-script callback) */
#else
void sideTripAskStep(s32 arg0)
#endif
{
    actionStateSet(lbl_803CA870, 0);
    menuObjectSpawn(lbl_80366184, arg0);
}
