#include "game/names.h"
#ifndef RN_8025EEF0_PRIM2D_H
#define RN_8025EEF0_PRIM2D_H
#include "game/rN_8025EEF0/calls.h"
/* Prim2D API of rJ_800799AC/fn_8007DEE4.cpp */
extern "C" {
void gfxStateBegin(void);                        /* begin state */
void gfxStateEnd(void);                        /* end state */
#if TARGET_PC
FE10_PROTO void gfxStateLoadTexture(p32arg, int b);
FE10_PROTO void gfxStateLoadSheetTexture(void* tex, p32arg, int f);
#else
void gfxStateLoadTexture(int a, int b);
void gfxStateLoadSheetTexture(void* tex, int a, int f);
#endif
void transformSetTranslateScale(f32 x, f32 y, f32 z, f32 s);  /* transform */
void gfxSetAlphaScale(int alpha);
void gfxDrawBegin(int type);
void gfxSetQuadRectOffset(f32 x, f32 y, f32 u, f32 v, f32 w, f32 h);
void drawStateQuadFinish(int mode);
void gfxDrawEnd(void);
}
#endif
