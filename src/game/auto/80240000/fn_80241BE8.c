#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void nodeUnblock(void *);
#else
M2C_UNK nodeUnblock(s32);
#endif

#if TARGET_PC
void procBaseConversationUpdate(s8 *arg0) /* host: the running Proc* (process-script callback) */
#else
void procBaseConversationUpdate(s32 arg0)
#endif
{
    nodeUnblock(arg0);
}
