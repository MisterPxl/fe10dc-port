#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void fadeColourPairStep(void *);
#else
M2C_UNK fadeColourPairStep(s32);
#endif

#if TARGET_PC
void procLightChangeUpdate(s8 *arg0) /* host: the running Proc* (process-script callback) */
#else
void procLightChangeUpdate(s32 arg0)
#endif
{
    fadeColourPairStep(arg0);
}
