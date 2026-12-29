#include "game/names.h"
#include "game/auto/m2c_prelude.h"
M2C_UNK waveWaterUpdate(s32);

#if TARGET_PC
void procWaveShaderUpdate(s8 *arg0) /* host: the running Proc* (process-script callback) */
#else
void procWaveShaderUpdate(s32 arg0)
#endif
{
    waveWaterUpdate(arg0);
}
