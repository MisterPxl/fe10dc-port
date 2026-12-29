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
void gaugeIconDraw(GProc* p, int alpha, int idx, int flag, f32 x, f32 y) {
/*P*/
    int d;
    int c;
    int b;
    int a;
    int f2;
    int fl;
    s16 ofs;
/*E*/
    f32 z = 405.0f;
    fl = 0x10;
    if (flag) {
        fl = 0x20;
        z -= 1.0f;
    }
    if (idx > 4) idx = 4;
    if (idx < 0) idx = 0;
    ofs = p->b47 == 0 ? 0 : -8;
    a = 6;
    if (p->b47 == 0) a = 0xB;
    b = 8;
    if (p->b47 == 0) b = 0x10;
    c = 0x48;
    if (p->b47 == 0) c = 0x40;
    d = 0x58;
    if (p->b47 == 0) d = 0x48;
    gfxStateBegin();
    transformSetTranslateScale(x + ofs, y, z, 1.0f);
    f2 = fl | 1;
    gfxStateLoadSheetTexture(p->font, a + idx, f2);
    gfxSetAlphaScale(alpha);
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetQuadRectOffset(0.0f, 0.0f, 0.0f, 0.0f, c, d);
    drawStateQuadFinish(0);
    gfxDrawEnd();
    gfxStateBegin();
    gfxDepthAdd(-0.1f);
    gfxStateLoadSheetTexture(p->font, b + idx, f2);
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetQuadRectOffset(0.0f, 0.0f, 0.0f, 0.0f, c, d);
    drawStateQuadFinish(0);
    gfxDrawEnd();
    gfxResetState();
}
}
