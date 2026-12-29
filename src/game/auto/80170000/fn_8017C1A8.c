#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void postEffectTransitionUpdate(void *);
#else
M2C_UNK postEffectTransitionUpdate(s32);
#endif

#if TARGET_PC
void procPostEffectUpdate(s8 *arg0) /* host: the running Proc* (process-script callback) */
#else
void procPostEffectUpdate(s32 arg0)
#endif
{
    postEffectTransitionUpdate(arg0);
}
