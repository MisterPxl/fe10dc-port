#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void unitDeathPoseOrHide(void *);
#else
M2C_UNK unitDeathPoseOrHide();
#endif

void procMuDeadEnd(s8 *arg0) {
#if TARGET_PC
    unitDeathPoseOrHide(fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0x30)));
#else
    unitDeathPoseOrHide(M2C_FIELD(arg0, s32 *, 0x30));
#endif
}
