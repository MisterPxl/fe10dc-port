#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void cameraSetZoomTier(void *, int);
#else
M2C_UNK cameraSetZoomTier();
#endif
M2C_UNK cameraUnlock();
s8 * cameraGetActive();

struct A44480 { u8 pad[0x30]; s8 f30; s16 f32; };
void cameraStateRestore(struct A44480 *arg0) {
    s8 *temp_r3;

    cameraUnlock();
    temp_r3 = cameraGetActive();
    if (temp_r3 != NULL) {
        cameraSetZoomTier(temp_r3, arg0->f30);
        M2C_FIELD(temp_r3, f32 *, 8) = (f32) arg0->f32;
    }
}

