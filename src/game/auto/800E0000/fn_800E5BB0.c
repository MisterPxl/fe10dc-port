#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void effectAimAtPair(void *, void *, void *);
#else
M2C_UNK effectAimAtPair();
#endif

void effectAimAtUnitRecord(
#if TARGET_PC
void *arg0, s8 *arg1
#else
s32 arg0, s8 *arg1
#endif
) {
#if TARGET_PC
    effectAimAtPair(arg0, 0, fe10_p32((u32)M2C_FIELD(arg1, s32 *, 0x3F0)));
#else
    effectAimAtPair(arg0, 0, M2C_FIELD(arg1, s32 *, 0x3F0));
#endif
}

