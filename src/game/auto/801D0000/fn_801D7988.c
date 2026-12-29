#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void tplGetTextureObject(void *, void *, unsigned int);
FE10_PROTO void spriteQuadDrawRect(int, int, int, int, int, void *, int);
#else
M2C_UNK tplGetTextureObject();
M2C_UNK spriteQuadDrawRect();
#endif
extern u8 lbl_8041EF60[0x20];
extern u8 lbl_804CBAC8[0x8];
extern u8 lbl_804CBAD0[0x8];
#if TARGET_PC
FE10_PROTO extern void *lbl_804CBDF8;
#else
extern s32 lbl_804CBDF8;
#endif

void popupWideArrowBarDraw(s16 arg0, s32 arg1, s32 arg2) {
    tplGetTextureObject(lbl_804CBDF8, lbl_8041EF60, 7);
    spriteQuadDrawRect(arg0, arg1, (s16) (M2C_FIELD(lbl_804CBAC8, s16 *, 4) - M2C_FIELD(lbl_804CBAC8, s16 *, 0)), (s16) (M2C_FIELD(lbl_804CBAC8, s16 *, 6) - M2C_FIELD(lbl_804CBAC8, s16 *, 2)), arg2, lbl_804CBAC8, 0);
    tplGetTextureObject(lbl_804CBDF8, lbl_8041EF60, 8);
    spriteQuadDrawRect((s16) (arg0 + (s16) (M2C_FIELD(lbl_804CBAC8, s16 *, 4) - M2C_FIELD(lbl_804CBAC8, s16 *, 0))), arg1, (s16) (M2C_FIELD(lbl_804CBAD0, s16 *, 4) - M2C_FIELD(lbl_804CBAD0, s16 *, 0)), (s16) (M2C_FIELD(lbl_804CBAD0, s16 *, 6) - M2C_FIELD(lbl_804CBAD0, s16 *, 2)), arg2, lbl_804CBAD0, 0);
}
