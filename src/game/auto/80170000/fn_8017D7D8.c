#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void waveWaterInit(unsigned char *);
#else
M2C_UNK waveWaterInit(s32);
#endif

#if TARGET_PC
void procWaveShaderStep(s8 *arg0) /* host: the running Proc* (process-script callback) */
#else
void procWaveShaderStep(s32 arg0)
#endif
{
    waveWaterInit(arg0);
}
