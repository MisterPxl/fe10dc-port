#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void nodeUnblock(void *);
FE10_PROTO void * scriptVmGetCurrent(void);
FE10_PROTO void * scriptVmStatus(void);
FE10_PROTO M2C_UNK scriptVmRunAndPop(char *);
#else
M2C_UNK nodeUnblock();
M2C_UNK scriptVmGetCurrent();
s32 scriptVmStatus();
M2C_UNK scriptVmRunAndPop(M2C_UNK);
#endif

#if TARGET_PC
void eventWaitScript(s8 *arg0) /* host: the running Proc* (process-script callback) */
#else
void eventWaitScript(s32 arg0)
#endif
{
    scriptVmRunAndPop(scriptVmGetCurrent());
    if (scriptVmStatus() != 6) {
        nodeUnblock(arg0);
    }
}
