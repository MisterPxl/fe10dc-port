#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void pointLightFadeStep(void *);
#else
M2C_UNK pointLightFadeStep(s32);
#endif

#if TARGET_PC
void procPointLightUpdate(s8 *arg0) /* host: the running Proc* (process-script callback) */
#else
void procPointLightUpdate(s32 arg0)
#endif
{
    pointLightFadeStep(arg0);
}
