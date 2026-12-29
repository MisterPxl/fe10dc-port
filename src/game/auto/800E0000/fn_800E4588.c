#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO int nodeCountWithScript(void *);
#else
M2C_UNK nodeCountWithScript();
#endif
extern u8 lbl_80384278[0x50];

#if TARGET_PC
s32 muEffectProcCount(void) {
    return nodeCountWithScript(lbl_80384278);
}
#else
void muEffectProcCount(void) {
    nodeCountWithScript(lbl_80384278);
}
#endif
