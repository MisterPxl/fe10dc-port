#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void nodeUnblock(void *);
#else
M2C_UNK nodeUnblock();
#endif
s32 fileTableIsReady(void *);

void procPreLoadUpdate(s8 *arg0) {
    M2C_UNK (*temp_r12)(s32);
    u16 temp_r4;

    temp_r4 = M2C_FIELD(arg0, u16 *, 0x70);
    M2C_FIELD(arg0, u16 *, 0x70) = (u16) (temp_r4 + 1);
    if ((temp_r4 > 0x2A30U) || (fileTableIsReady(arg0 + 0x30) != 0)) {
#if TARGET_PC   /* +0x78: 32-bit code slot (Wii address); +0x18: the parent proc slot */
        {
            void (*cb)(void*) = (void (*)(void*))fe10_p32(M2C_FIELD(arg0, u32 *, 0x78));
            if (cb != NULL) {
                cb(fe10_p32(M2C_FIELD(arg0, u32 *, 0x18)));
            }
        }
#else
        temp_r12 = M2C_FIELD(arg0, M2C_UNK (**)(s32), 0x78);
        if (temp_r12 != NULL) {
            temp_r12(M2C_FIELD(arg0, s32 *, 0x18));
        }
#endif
        nodeUnblock(arg0);
    }
}
