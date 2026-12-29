#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void nodeDestroy(void *);
#else
M2C_UNK nodeDestroy();
#endif

s32 procLeafChildEndCheck(s8 *arg0, u32 arg1) {
    if ((u32) M2C_FIELD(arg0, u32 *, 0x30) == arg1) {
#if TARGET_PC
        nodeDestroy(fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0x18)));
#else
        nodeDestroy(M2C_FIELD(arg0, s32 *, 0x18));
#endif
    }
    return 0;
}
