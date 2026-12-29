#include "game/names.h"
#include "game/rE_800E5DE4/types.h"
#pragma auto_inline off
#if TARGET_PC
typedef struct GProc { u8 pad[0x3C]; FE10_P32(void) font; u8 pad40[7]; u8 b47; } GProc;
#else
typedef struct GProc { u8 pad[0x3C]; void* font; u8 pad40[7]; u8 b47; } GProc;
#endif
extern "C" {
extern int lbl_804CA498;
extern int lbl_804CA49C;
extern int lbl_804CA4A0;
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
extern void transformSetTranslateScale(f32, f32, f32, f32);
#if TARGET_PC
extern FE10_PROTO void gfxStateLoadSheetTexture(void*, p32arg, int);
#else
extern void gfxStateLoadSheetTexture(void*, int, int);
#endif
extern void gfxSetAlphaScale(u8);
extern void gfxResetState(void);
extern void gfxDepthAdd(f32);
extern void* textColourGet(int);
extern void numberDrawDigits(int, int, int, void*, int, int, int, int, int, int);
extern void gfxDrawBegin(int);
extern void gfxSetQuadRectOffset(f32, f32, f32, f32, f32, f32);
extern void drawStateQuadFinish(int);
extern void gfxDrawEnd(void);
extern void gfxSetQuadRect(f32, f32, f32, f32);
extern void gfxSetQuadUvRect(f32, f32, f32, f32);
extern void gfxSetQuadCorner2Pos(f32, f32);
void namePlateDrawNumbers(GProc* p, int alpha, int s1, int s2, int flag, f32 x, f32 y, f32 tx, f32 ty) {
/*P*/
    int b;
    int a;
    int w;
    s16 ofs;
    int fl;
/*E*/
    f32 z = 401.0f;
    fl = 0x10;
    if (flag) {
        fl = 0x20;
        z -= 1.0f;
    }
    ofs = p->b47 == 0 ? 0 : -8;
    w = 0x1F;
    if (p->b47 == 0) w = 0x1B;
    a = 0x34;
    if (p->b47 == 0) a = 0x2F;
    b = 0x34;
    if (p->b47 == 0) b = 0x2B;
    gfxStateBegin();
    transformSetTranslateScale(x + ofs, y, z, 1.0f);
    int f2 = fl | 1;
    gfxStateLoadSheetTexture(p->font, 0x19, f2);
    gfxSetAlphaScale(alpha);
    gfxStateEnd();
    {
        int h = 0x18;
        numberDrawDigits(w + tx, h + ty, 2, textColourGet(1), 0, 0, 0x11, 0x17, 0xF, s1);
    }
    gfxStateBegin();
    gfxStateLoadSheetTexture(p->font, 0x1A, f2);
    gfxStateEnd();
    numberDrawDigits(a, b, 2, textColourGet(4), 0, 0, 0xB, 0xF, 9, s2);
    gfxResetState();
}
}
