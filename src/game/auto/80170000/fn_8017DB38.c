#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void nodeUnblock(void *);
FE10_PROTO int cameraIsStillMoving(int);
#else
M2C_UNK nodeUnblock();
s32 cameraIsStillMoving();
#endif

void procFocusUpdate(s8 *arg0) {
    M2C_UNK (*temp_r12)(s32);

    if (cameraIsStillMoving(M2C_FIELD(arg0, u8 *, 0x34)) == 0) {
#if TARGET_PC
        temp_r12 = ((M2C_UNK (*)(s32))fe10_p32(M2C_FIELD(arg0, u32 *, 0x30)));
#else
        temp_r12 = M2C_FIELD(arg0, M2C_UNK (**)(s32), 0x30);
#endif
        if (temp_r12 != NULL) {
            temp_r12(M2C_FIELD(arg0, s32 *, 0x18));
        }
        nodeUnblock(arg0);
    }
}
