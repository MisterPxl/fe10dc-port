#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * spriteCreateActive(void *, void *);
#else
s8 * spriteCreateActive();
#endif
extern u8 lbl_80387A78[0x20];

#if TARGET_PC
void procFrameWaitAnyKeySpawn(s8 *arg0, s16 arg1) /* host: the running Proc* (process-script callback) */
#else
void procFrameWaitAnyKeySpawn(s32 arg0, s16 arg1)
#endif
{
    M2C_FIELD(spriteCreateActive(lbl_80387A78, arg0), s16 *, 0x32) = arg1;
}
