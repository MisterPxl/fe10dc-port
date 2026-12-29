#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void gCameraRenderCommandAppend(int, void *, void *);
#else
M2C_UNK gCameraRenderCommandAppend();
#endif
M2C_UNK nodeUnblock(void *);
#if TARGET_PC
FE10_PROTO float mapGridCornerHeightChecked(void *, char, char, int);
#else
f32 mapGridCornerHeightChecked();
#endif
extern u8 scriptPointMarkerDraw[0x2d0];
extern u8 lbl_803EC898[0x15867];

void scriptPointProcFadeOutUpdate(s8 *arg0) {
    u8 temp_r4;

    temp_r4 = M2C_FIELD(arg0, u8 *, 0x37);
    if (temp_r4 <= 4U) {
        nodeUnblock(arg0);
        return;
    }
    M2C_FIELD(arg0, u8 *, 0x37) = (u8) (temp_r4 - 4);
    M2C_FIELD(arg0, f32 *, 0x40) = mapGridCornerHeightChecked(lbl_803EC898, (s8) M2C_FIELD(arg0, s16 *, 0x30), (s8) M2C_FIELD(arg0, s16 *, 0x32), 0);
    M2C_FIELD(arg0, f32 *, 0x44) = mapGridCornerHeightChecked(lbl_803EC898, (s8) M2C_FIELD(arg0, s16 *, 0x30), (s8) M2C_FIELD(arg0, s16 *, 0x32), 1);
    M2C_FIELD(arg0, f32 *, 0x48) = mapGridCornerHeightChecked(lbl_803EC898, (s8) M2C_FIELD(arg0, s16 *, 0x30), (s8) M2C_FIELD(arg0, s16 *, 0x32), 2);
    M2C_FIELD(arg0, f32 *, 0x4C) = mapGridCornerHeightChecked(lbl_803EC898, (s8) M2C_FIELD(arg0, s16 *, 0x30), (s8) M2C_FIELD(arg0, s16 *, 0x32), 3);
    gCameraRenderCommandAppend(3, scriptPointMarkerDraw, arg0);
}
