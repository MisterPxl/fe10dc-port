#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void gSceneDeferredCallAdd(void*, void *);
#else
void gSceneDeferredCallAdd(void*, s32);
#endif
void gSceneCaptureBufferReleaseDeferred(void);
extern u8 postEffectBuffersDestroy[0x4c];
void procPostEffectDtor(u8 *arg0) {
    s32 *p = (s32*)(arg0 + 0x30);
    if (*p != 0) {
#if TARGET_PC
        gSceneDeferredCallAdd(postEffectBuffersDestroy, fe10_i2p(*p));
#else
        gSceneDeferredCallAdd(postEffectBuffersDestroy, *p);
#endif
        *p = 0;
    }
    if (arg0[0x40] != 0) {
        gSceneCaptureBufferReleaseDeferred();
    }
}
