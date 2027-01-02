#include "game/names.h"
#if TARGET_PC
#include "fe10/panel_replay.h"
#endif
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
M2C_UNK gfxStateBegin();
M2C_UNK gfxStateEnd();
#if TARGET_PC
FE10_PROTO void gfxStateLoadTexture(void *, unsigned short);
FE10_PROTO void gfxStateLoadSheetTexture(void *, void *, unsigned short);
FE10_PROTO void transformSetTranslateScale(float, float, float, float);
FE10_PROTO void gfxDepthAdd(float);
FE10_PROTO void gfxSetAlphaScale(unsigned char);
FE10_PROTO void gfxDrawBegin(unsigned int);
#else
M2C_UNK gfxStateLoadTexture();
M2C_UNK gfxStateLoadSheetTexture();
M2C_UNK transformSetTranslateScale();
M2C_UNK gfxDepthAdd();
M2C_UNK gfxSetAlphaScale();
M2C_UNK gfxDrawBegin();
#endif
M2C_UNK gfxDrawEnd();
#if TARGET_PC
FE10_PROTO void gfxSetQuadRectOffset(float, float, float, float, float, float);
#else
M2C_UNK gfxSetQuadRectOffset();
#endif
M2C_UNK gfxQuadFlipU();
#if TARGET_PC
FE10_PROTO void drawStateQuadFinish(int);
FE10_PROTO int textLineHeightScaled(float, int);
FE10_PROTO void textDrawAligned(int, int, int, char *);
#else
M2C_UNK drawStateQuadFinish();
s32 textLineHeightScaled();
M2C_UNK textDrawAligned();
#endif
extern u8 lbl_80365D94[0xc];
extern f32 lbl_804CD4B8;
extern f32 lbl_804CD4F0;
extern f32 lbl_804CD4FC;
extern f32 lbl_804CD520;
extern f32 lbl_804CD548;

void nameWindowDraw(s8 *arg0) {
    s32 temp_r31_2;
    u8 temp_r31;

#if TARGET_PC
    fe10_menu_begin(arg0, arg0, FE10_NAME);
#endif
    temp_r31 = M2C_FIELD(arg0, u8 *, 0x38);
    gfxStateBegin();
    transformSetTranslateScale((f32) M2C_FIELD(arg0, s16 *, 0x30), (f32) M2C_FIELD(arg0, s16 *, 0x32), (f32) M2C_FIELD(arg0, s16 *, 0x34), lbl_804CD4F0);
#if TARGET_PC
    gfxStateLoadSheetTexture(fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0x40)), fe10_i2p(temp_r31 + 1), 0x11);
#else
    gfxStateLoadSheetTexture(M2C_FIELD(arg0, s32 *, 0x40), temp_r31 + 1, 0x11);
#endif
    gfxSetAlphaScale(M2C_FIELD(arg0, u8 *, 0x36));
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetQuadRectOffset(lbl_804CD4B8, lbl_804CD4B8, lbl_804CD4B8, lbl_804CD4B8, lbl_804CD4FC, lbl_804CD548);
    if ((u8) M2C_FIELD(arg0, u8 *, 0x37) == 1) {
        gfxQuadFlipU();
    }
    drawStateQuadFinish(0);
    gfxDrawEnd();
    gfxStateBegin();
    gfxDepthAdd(lbl_804CD520);
    gfxStateLoadTexture(0, 0x13);
    gfxStateEnd();
#if TARGET_PC   /* declared (f32 scale, int idx): m2c listed the args in register order r3, f1 */
    temp_r31_2 = textLineHeightScaled(lbl_804CD4F0, -1) >> 1;
#else
    temp_r31_2 = textLineHeightScaled(-1, lbl_804CD4F0) >> 1;
#endif
    gfxDrawBegin(5);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x3C) != 0) {
#if TARGET_PC
        textDrawAligned(0x64, 0x16 - temp_r31_2, 2, fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0x3C)));
#else
        textDrawAligned(0x64, 0x16 - temp_r31_2, 2, M2C_FIELD(arg0, s32 *, 0x3C));
#endif
    } else {
        textDrawAligned(0x64, 0x16 - temp_r31_2, 2, lbl_80365D94 + 3);
    }
    gfxDrawEnd();
#if TARGET_PC
    fe10_menu_end();
#endif
}

