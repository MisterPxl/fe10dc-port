#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void nodeUnblock(void *);
FE10_PROTO int unitAnimIsIdleOrBlocked(void *);
#else
M2C_UNK nodeUnblock();
s32 unitAnimIsIdleOrBlocked();
#endif

void procUnitAnimRecordWaitCond(s8 *arg0) {
#if TARGET_PC
    if (unitAnimIsIdleOrBlocked(((s8 *)fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0x30)))) != 0) {
#else
    if (unitAnimIsIdleOrBlocked(M2C_FIELD(arg0, s32 *, 0x30)) != 0) {
#endif
        nodeUnblock(arg0);
    }
}
