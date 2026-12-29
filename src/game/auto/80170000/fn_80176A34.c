#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void sceneCallbackRegister(int, unsigned char, void *, void *);
#else
M2C_UNK sceneCallbackRegister();
#endif
extern u8 screenFadeQuadDraw[0x40];

void screenFadeQuadDrawRegister(s32 arg0) {
    sceneCallbackRegister(3, arg0, screenFadeQuadDraw, 0);
}
