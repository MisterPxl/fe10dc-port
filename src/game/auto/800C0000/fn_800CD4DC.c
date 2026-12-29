#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * procFindByScript(void *);
#else
s8 * procFindByScript();
#endif
extern u8 lbl_803832E0[0x680];

s32 gameControllerWord60(void) {
    return M2C_FIELD(procFindByScript(lbl_803832E0), s32 *, 0x60);
}
