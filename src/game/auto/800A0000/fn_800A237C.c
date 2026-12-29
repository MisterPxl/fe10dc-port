#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * procFindByScript(void *);
#else
M2C_UNK procFindByScript();
#endif
extern u8 lbl_80381BF0[0x2c];

void
#if TARGET_PC
*
#endif
procTutEventFind(void) {
#if TARGET_PC
    return procFindByScript(lbl_80381BF0);
#else
    procFindByScript(lbl_80381BF0);
#endif
}
