#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void sceneCallbackRegister(int, unsigned char, void *, void *);
#else
M2C_UNK sceneCallbackRegister();
#endif
extern u8 trailRibbonDraw[0x430];

void trailDrawRegister(s8 *arg0) {
    M2C_UNK var_r3;

    var_r3 = 3;
    if (M2C_FIELD(arg0, u8 *, 0x50) & 8) {
        var_r3 = 4;
    }
    sceneCallbackRegister(var_r3, 0x97, trailRibbonDraw, arg0);
}
