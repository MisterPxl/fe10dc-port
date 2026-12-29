#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void unitModelSetAlpha(void *, int);
FE10_PROTO void unitAnimModeApply(void *, int);
#else
M2C_UNK unitModelSetAlpha();
M2C_UNK unitAnimModeApply();
#endif

void procMuRescueEnd(s8 *arg0) {
#if TARGET_PC
    unitAnimModeApply(fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0x34)), -1);
#else
    unitAnimModeApply(M2C_FIELD(arg0, s32 *, 0x34), -1);
#endif
#if TARGET_PC
    unitModelSetAlpha(fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0x34)), 0);
#else
    unitModelSetAlpha(M2C_FIELD(arg0, s32 *, 0x34), 0);
#endif
}
