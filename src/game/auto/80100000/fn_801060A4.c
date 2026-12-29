#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * procMcReadSpawn(void *, void *);
#else
M2C_UNK procMcReadSpawn();
#endif

void openSeqMcReadSpawn(s8 *arg0) {
#if TARGET_PC
    procMcReadSpawn(fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0x54)), arg0);
#else
    procMcReadSpawn(M2C_FIELD(arg0, s32 *, 0x54), arg0);
#endif
}
