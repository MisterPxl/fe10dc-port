#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void nodeUnblock(void *);
#else
M2C_UNK nodeUnblock();
#endif

void procCpPerformUpdate(s8 *arg0) {
    u32 (*temp_r12)();
    u32 var_r3;

#if TARGET_PC
    temp_r12 = ((u32 (*)())fe10_p32(M2C_FIELD(arg0, u32 *, 0x30)));
#else
    temp_r12 = M2C_FIELD(arg0, u32 (**)(), 0x30);
#endif
    if (temp_r12 != NULL) {
        var_r3 = temp_r12();
    } else {
        var_r3 = 1U;
    }
    if (var_r3 == 1U) {
        nodeUnblock(arg0);
    }
}
