#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void heapFreeAligned(void *);
#else
M2C_UNK heapFreeAligned();
#endif
#if TARGET_PC
extern u32 lbl_804CB0A8;   /* 32-bit slot (gSceneCaptureBufferReserve stores the window offset) */
#else
extern s32 lbl_804CB0A8;
#endif
extern s32 lbl_804CB0AC;
extern s32 lbl_804CB0B0;

void gSceneCaptureBufferRelease(void) {
    s32 temp_r0;

    temp_r0 = lbl_804CB0AC - 1;
    lbl_804CB0AC = temp_r0;
    if (temp_r0 == 0) {
#if TARGET_PC
        heapFreeAligned(lbl_804CB0A8 ? fe10_p32(lbl_804CB0A8) : 0);
#else
        heapFreeAligned(lbl_804CB0A8);
#endif
        lbl_804CB0A8 = 0;
        lbl_804CB0B0 = 0;
    }
}
