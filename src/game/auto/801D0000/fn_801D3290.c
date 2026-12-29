#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void procHoldCountInc(void *);
FE10_PROTO void procLockInc(void *);
FE10_PROTO void * procBaseConversationSpawn(void *);
#else
M2C_UNK procHoldCountInc();
M2C_UNK procLockInc();
M2C_UNK procBaseConversationSpawn();
#endif

void procBaseConversationEnterHold(s8 *arg0) {
#if TARGET_PC
    procHoldCountInc(fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0x4C)));
#else
    procHoldCountInc(M2C_FIELD(arg0, s32 *, 0x4C));
#endif
    procLockInc(arg0);
    procBaseConversationSpawn(arg0);
}
