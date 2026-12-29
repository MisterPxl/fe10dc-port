#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void gSceneDeferredCallAdd(void (*)(void *), void *);
#else
M2C_UNK gSceneDeferredCallAdd();
#endif
extern u8 gSceneCaptureBufferRelease[0x40];

void gSceneCaptureBufferReleaseDeferred(void) {
    gSceneDeferredCallAdd(gSceneCaptureBufferRelease, 0);
}
