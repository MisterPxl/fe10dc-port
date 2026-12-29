#include "game/names.h"
#include "game/auto/m2c_prelude.h"
s8 * gActorOwnerClip(void *);
#if TARGET_PC
FE10_PROTO void valueSliderDraw(float, float, float, int, int);
#else
M2C_UNK valueSliderDraw();
#endif

void actorAnimPositionBarDraw(s8 *arg0, f32 farg0, f32 farg1) {
    s8 *temp_r3;

    if (arg0 != NULL) {
        temp_r3 = gActorOwnerClip(arg0);
        if (temp_r3 != NULL) {
#if TARGET_PC
            valueSliderDraw(farg0, farg1, M2C_FIELD(arg0, f32 *, 0x58), M2C_FIELD(temp_r3, s32 *, 0x14), M2C_FIELD(temp_r3, s32 *, 0x18));
#else
            valueSliderDraw(M2C_FIELD(temp_r3, s32 *, 0x14), M2C_FIELD(temp_r3, s32 *, 0x18), farg0, farg1, M2C_FIELD(arg0, f32 *, 0x58));
#endif
        }
    }
}
