#include "game/names.h"
#include "game/auto/m2c_prelude.h"
M2C_UNK actionOpenSideTripAskMenu(s32);

#if TARGET_PC
void sideTripAskEndThunk(s8 *arg0) /* host: the running Proc* (process-script callback) */
#else
void sideTripAskEndThunk(s32 arg0)
#endif
{
    actionOpenSideTripAskMenu(arg0);
}
