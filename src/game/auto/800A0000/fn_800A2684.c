#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void nodeTableDestroyByScript(void *);
#else
M2C_UNK nodeTableDestroyByScript();
#endif
extern u8 lbl_80381C1C[0x14];

s32 scriptGameUnbind(void) {
    nodeTableDestroyByScript(lbl_80381C1C);
    return 1;
}
