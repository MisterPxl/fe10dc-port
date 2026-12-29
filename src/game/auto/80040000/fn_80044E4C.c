#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void supportEffectStart(void *);
FE10_PROTO unsigned char eventStateIsBattle(void);
#else
M2C_UNK supportEffectStart();
s32 eventStateIsBattle();
#endif

#if TARGET_PC
void supportEffectStartIfNotBattle(s8 *arg0) /* host: the running Proc* (process-script callback) */
#else
void supportEffectStartIfNotBattle(s32 arg0)
#endif
{
    if (eventStateIsBattle() == 0) {
        supportEffectStart(arg0);
    }
}
