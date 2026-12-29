#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void tplGetTextureObject(void *, void *, unsigned int);
FE10_PROTO void windowFrameDrawMain(int, int, int, int, int, int);
#else
M2C_UNK tplGetTextureObject();
M2C_UNK windowFrameDrawMain();
#endif
M2C_UNK gfxStateBegin();
M2C_UNK gfxStateEnd();
#if TARGET_PC
FE10_PROTO void drawStateMatrixSetDepth(float, void *);
#else
M2C_UNK drawStateMatrixSetDepth();
#endif
#if TARGET_PC
FE10_PROTO float * drawStateMatrixGet(float *);
FE10_PROTO void gfxDepthAdd(float);
FE10_PROTO void spriteQuadDrawRect(int, int, int, int, int, void *, int);
#else
s32 drawStateMatrixGet();
M2C_UNK gfxDepthAdd();
M2C_UNK spriteQuadDrawRect();
#endif
extern u8 lbl_8041EF60[0x20];
extern u8 lbl_804CBBE0[0x8];
extern u8 lbl_804CBBE8[0x8];
#if TARGET_PC
FE10_PROTO extern void *lbl_804CBDF8;
#else
extern s32 lbl_804CBDF8;
#endif
extern f32 lbl_804CF7E0;
extern f32 lbl_804CF7E4;
extern f32 lbl_804CF7F4;

void supportUnitRowFrameDraw(
#if TARGET_PC
s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4
#else
s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, M2C_UNK arg_sp0
#endif
) {
    f32 spC;
    f32 sp8;
#if TARGET_PC
    f32 *temp_r27;
    f32 *temp_r31;
#else
    s32 temp_r27;
    s32 temp_r31;
#endif

    temp_r31 = drawStateMatrixGet(&spC);
    temp_r27 = drawStateMatrixGet(&sp8);
    gfxStateBegin();
    gfxDepthAdd(lbl_804CF7E0);
    gfxStateEnd();
    windowFrameDrawMain(arg0, arg1, arg2, arg3, 0, 1);
    gfxStateBegin();
    gfxDepthAdd(lbl_804CF7E4);
    gfxStateEnd();
#if TARGET_PC
    drawStateMatrixSetDepth(sp8, temp_r27);
#else
    drawStateMatrixSetDepth(temp_r27, sp8);
#endif
    gfxStateBegin();
    gfxDepthAdd(lbl_804CF7F4);
    gfxStateEnd();
    tplGetTextureObject(lbl_804CBDF8, lbl_8041EF60, 0x36);
    spriteQuadDrawRect((s16) (arg0 + 3), (s16) (arg1 + 6), (s16) (M2C_FIELD(lbl_804CBBE0, s16 *, 4) - M2C_FIELD(lbl_804CBBE0, s16 *, 0)), (s16) (M2C_FIELD(lbl_804CBBE0, s16 *, 6) - M2C_FIELD(lbl_804CBBE0, s16 *, 2)), arg4, lbl_804CBBE0, 0);
    gfxStateBegin();
    gfxDepthAdd(lbl_804CF7F4);
    gfxStateEnd();
    tplGetTextureObject(lbl_804CBDF8, lbl_8041EF60, 0x37);
    spriteQuadDrawRect((s16) (arg0 + 0x20), (s16) (arg1 + 2), (s16) (M2C_FIELD(lbl_804CBBE8, s16 *, 4) - M2C_FIELD(lbl_804CBBE8, s16 *, 0)), (s16) (M2C_FIELD(lbl_804CBBE8, s16 *, 6) - M2C_FIELD(lbl_804CBBE8, s16 *, 2)), arg4, lbl_804CBBE8, 0);
#if TARGET_PC
    drawStateMatrixSetDepth(spC, temp_r31);
#else
    drawStateMatrixSetDepth(temp_r31, spC);
#endif
}
