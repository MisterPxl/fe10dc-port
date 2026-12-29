#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void listDrawRows(void *);
#else
M2C_UNK listDrawRows(s32);
#endif

#if TARGET_PC
void procBaseForgeShopDraw(s8 *arg0) /* host: the running Proc* (process-script callback) */
#else
void procBaseForgeShopDraw(s32 arg0)
#endif
{
    listDrawRows(arg0);
}
