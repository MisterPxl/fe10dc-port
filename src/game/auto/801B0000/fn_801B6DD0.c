#include "game/names.h"
#include "game/auto/m2c_prelude.h"
M2C_UNK gfxStateBegin();
M2C_UNK gfxStateEnd();
#if TARGET_PC
FE10_PROTO void gfxStateLoadSheetTexture(void *, void *, unsigned short);
FE10_PROTO void transformSetTranslateScale(float, float, float, float);
#else
M2C_UNK gfxStateLoadSheetTexture();
M2C_UNK transformSetTranslateScale();
#endif
M2C_UNK gfxClearStateCallback();
#if TARGET_PC
FE10_PROTO void gfxSetAlphaScale(unsigned char);
FE10_PROTO void gfxDrawBegin(unsigned int);
#else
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
extern f32 lbl_804CF2C4;
extern f32 lbl_804CF2C8;
extern f32 lbl_804CF2CC;
extern f32 lbl_804CF340;
extern f32 lbl_804CF344;

void unitListColumnHeaderDraw(s8 *arg0, s32 arg1, f32 farg0, f32 farg1) {
    s32 temp_r3;

    gfxStateBegin();
    gfxClearStateCallback();
    gfxSetAlphaScale(0xFF);
    gfxStateEnd();
    gfxStateBegin();
    transformSetTranslateScale(farg0, farg1, lbl_804CF2C4, lbl_804CF2C8);
#if TARGET_PC
    gfxStateLoadSheetTexture(fe10_i2p(arg1), 2, 0x11);
#else
    gfxStateLoadSheetTexture(arg1, 2, 0x11);
#endif
    gfxStateEnd();
    gfxDrawBegin(1);
    temp_r3 = M2C_FIELD(arg0, u8 *, 0x22) * 0x24;
#if TARGET_PC   /* six float args x, y, u, v(row), w, h: the leading int was a stale r3 in the m2c output */
    gfxSetQuadRectOffset(lbl_804CF2CC, lbl_804CF2CC, lbl_804CF2CC, (f32) temp_r3, lbl_804CF340, lbl_804CF344);
#else
    gfxSetQuadRectOffset(temp_r3, lbl_804CF2CC, lbl_804CF2CC, lbl_804CF2CC, (f32) temp_r3, lbl_804CF340, lbl_804CF344);
#endif
    drawStateQuadFinish(1);
    gfxDrawEnd();
}
