#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
extern u32 lbl_804CB0A8;   /* 32-bit slot (gSceneCaptureBufferReserve stores the window offset) */
#else
extern s32 lbl_804CB0A8;
#endif

s32
#if TARGET_PC
*
#endif
gSceneCaptureBufferGet(void) {
#if TARGET_PC
    return (u8*)fe10_p32(lbl_804CB0A8);
#else
    return lbl_804CB0A8;
#endif
}
