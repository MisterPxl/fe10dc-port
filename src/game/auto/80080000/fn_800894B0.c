#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void gCameraRenderCommandAppend(int, void *, void *);
#else
M2C_UNK gCameraRenderCommandAppend();
#endif

s32 nodeOpAddDrawCallbackArg(s8 *arg0) {
    s8 *temp_r5;

#if TARGET_PC
    temp_r5 = ((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 4)));
#else
    temp_r5 = M2C_FIELD(arg0, s8 **, 4);
#endif
#if TARGET_PC
    gCameraRenderCommandAppend((s16) ((u32) M2C_FIELD(temp_r5, u32 *, 0) >> 0x10U), fe10_p32((u32)M2C_FIELD(temp_r5, s32 *, 4)), fe10_p32((u32)M2C_FIELD(temp_r5, s32 *, 8)));
#else
    gCameraRenderCommandAppend((s16) ((u32) M2C_FIELD(temp_r5, u32 *, 0) >> 0x10U), M2C_FIELD(temp_r5, s32 *, 4), M2C_FIELD(temp_r5, s32 *, 8));
#endif
#if TARGET_PC
    M2C_FIELD(arg0, u32 *, 4) = fe10_c32((const void*)((s8 *) (((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 4))) + 0xC)));
#else
    M2C_FIELD(arg0, s8 **, 4) = (s8 *) (M2C_FIELD(arg0, s8 **, 4) + 0xC);
#endif
    return 1;
}
