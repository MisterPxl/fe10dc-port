#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void gCameraSetScreenSpace(void *);
FE10_PROTO void gCameraResetScreenRect(void *);
FE10_PROTO void fadeQuadDrawRect(int, int, int, int);
#else
M2C_UNK gCameraSetScreenSpace();
M2C_UNK gCameraResetScreenRect();
M2C_UNK fadeQuadDrawRect();
#endif

void screenFadeQuadDraw(void) {
    gCameraSetScreenSpace(0);
    fadeQuadDrawRect(0, 0, 0x260, 0x1C0);
    gCameraResetScreenRect(0);
}
