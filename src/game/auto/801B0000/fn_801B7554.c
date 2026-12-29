#include "game/names.h"
#include "game/auto/m2c_prelude.h"
M2C_UNK gfxStateBegin();
M2C_UNK gfxStateEnd();
#if TARGET_PC
FE10_PROTO void gfxStateLoadSheetTexture(void *, void *, unsigned short);
FE10_PROTO void transformSetTranslateScale(float, float, float, float);
FE10_PROTO void gfxSetStateCallback(int, int);
FE10_PROTO void gfxSetAlphaScale(unsigned char);
FE10_PROTO void gfxDrawBegin(unsigned int);
#else
M2C_UNK gfxStateLoadSheetTexture();
M2C_UNK transformSetTranslateScale();
M2C_UNK gfxSetStateCallback();
M2C_UNK gfxSetAlphaScale();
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
extern u8 unitListSetScissorRightFull[0x14];
extern f32 lbl_804CF2C4;
extern f32 lbl_804CF2C8;
extern f32 lbl_804CF2CC;
extern f32 lbl_804CF358;
extern f32 lbl_804CF35C;

void unitListPageBannerDraw(s8 *arg0, s32 arg1, f32 farg0, f32 farg1) {
    s32 temp_r3;

    gfxStateBegin();
    transformSetTranslateScale(farg0, farg1, lbl_804CF2C4, lbl_804CF2C8);
#if TARGET_PC
    gfxStateLoadSheetTexture(fe10_i2p(arg1), 1, 0x11);
#else
    gfxStateLoadSheetTexture(arg1, 1, 0x11);
#endif
#if TARGET_PC   /* the callback slot holds the Wii address (renderDrawListFlush maps it back) */
    gfxSetStateCallback((int)fe10_c32((const void*)unitListSetScissorRightFull), 0);
#else
    gfxSetStateCallback(unitListSetScissorRightFull, 0);
#endif
    gfxSetAlphaScale(0xC0);
    gfxStateEnd();
    gfxDrawBegin(1);
    temp_r3 = M2C_FIELD(arg0, u8 *, 0x23) * 0x18;
#if TARGET_PC   /* six float args x, y, u, v(row), w, h: the leading int was a stale r3 in the m2c output */
    gfxSetQuadRectOffset(lbl_804CF2CC, lbl_804CF2CC, lbl_804CF2CC, (f32) temp_r3, lbl_804CF358, lbl_804CF35C);
#else
    gfxSetQuadRectOffset(temp_r3, lbl_804CF2CC, lbl_804CF2CC, lbl_804CF2CC, (f32) temp_r3, lbl_804CF358, lbl_804CF35C);
#endif
    drawStateQuadFinish(0);
    gfxDrawEnd();
}
