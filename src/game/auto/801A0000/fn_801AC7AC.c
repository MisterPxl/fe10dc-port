#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
M2C_UNK gfxStateBegin();
M2C_UNK gfxStateEnd();
#if TARGET_PC
FE10_PROTO void gfxStateLoadSheetTexture(void *, void *, unsigned short);
FE10_PROTO void transformSetTranslateScale(float, float, float, float);
#else
M2C_UNK gfxStateLoadSheetTexture();
M2C_UNK transformSetTranslateScale();
#endif
M2C_UNK gfxResetState();
#if TARGET_PC
FE10_PROTO void gfxDrawBegin(unsigned int);
#else
M2C_UNK gfxDrawBegin();
#endif
M2C_UNK gfxDrawEnd();
#if TARGET_PC
FE10_PROTO void gfxSetQuadRectOffset(float, float, float, float, float, float);
FE10_PROTO void drawStateQuadFinish(int);
#else
M2C_UNK gfxSetQuadRectOffset();
M2C_UNK drawStateQuadFinish();
#endif
extern f32 lbl_804CF000;
extern f32 lbl_804CF004;
extern f32 lbl_804CF020;
extern f32 lbl_804CF03C;
extern f32 lbl_804CF040;

void gfxSetAlphaScale(u8);
void statusOverlayDrawIcon(
#if TARGET_PC
void *arg0, s32 arg1, s32 arg2, f32 farg0, f32 farg1
#else
s32 arg0, s32 arg1, s32 arg2, f32 farg0, f32 farg1
#endif
) {
    s16 var_r31;

    gfxStateBegin();
    transformSetTranslateScale(farg0, farg1, lbl_804CF020, lbl_804CF000);
    gfxStateLoadSheetTexture(arg0, 1, 0x11);
    gfxSetAlphaScale(arg2);
    gfxStateEnd();
    var_r31 = 0x80 - (arg1 * 8);
    if (var_r31 > 0xE0) {
        var_r31 = 0xE0;
    }
    if (var_r31 < 0) {
        var_r31 = 0;
    }
    gfxDrawBegin(1);
    gfxSetQuadRectOffset((f32) -var_r31, lbl_804CF004, lbl_804CF004, lbl_804CF004, lbl_804CF03C, lbl_804CF040);
    drawStateQuadFinish(0);
    gfxDrawEnd();
    gfxResetState();
}

