#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void nodeTableDestroyByScript(void *);
#else
M2C_UNK nodeTableDestroyByScript();
#endif
extern u8 lbl_80387AC8[0x38];

void procTraceKill(void) {
    nodeTableDestroyByScript(lbl_80387AC8);
}
