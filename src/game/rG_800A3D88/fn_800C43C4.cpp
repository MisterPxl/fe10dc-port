#include "game/names.h"
#include "game/rG_800A3D88/types.h"
#if TARGET_PC
#include "fe10/wgpipe.h" /* host: pipe stores go to the GX layer without a store fault */
#endif

// Draws a textured quad at (x, y) with the size and colour mode set in the record.
extern "C" {
typedef f32 Mt[3][4];
struct Col { u8 r, g, b, a; };
#if TARGET_PC
struct Quad { int x, y, w, h; u8 p10[4]; Mt m14; FE10_P32(void) m44; int m48; int m4c; u8 m50; };
#else
struct Quad { int x, y, w, h; u8 p10[4]; Mt m14; void* m44; int m48; int m4c; u8 m50; };
#endif
void tplGetTextureObject(void*, void*, int);
void gfxLoadTextureObjectCached(void*, int);
void gfxSetCurrentMatrixCached(int);
void fn_803128AC(Mt, f32, f32, f32);
void fn_80312378(const void*, const void*, void*);
void fn_80307E48(Mt, int);
void gfxSetTextureGeneratorCountCached(int);
void gfxSetTextureCoordGenCached(int, int, int, int);
void gfxSetCombinerStageCountCached(int);
void fn_80306DDC(int, Col);
void fn_80306FD8(int, int, int, int, int);
void gfxSetCombinerOrderCached(int, int, int, int);
void gfxSetCombinerSwapModeCached(int, int, int);
void gfxSetCombinerColorOpCached(int, int, int, int, int, int);
void gfxSetCombinerAlphaOpCached(int, int, int, int, int, int);
void gfxSetCombinerColorInputCached(int, int, int, int, int);
void gfxSetCombinerAlphaInputCached(int, int, int, int, int);
void fn_80304314(int, int, int);
#if TARGET_PC
#define FIFO_F fe10_wgpipe.f32
#else
#define FIFO_F (*(volatile f32*)0xCC008000)
#endif
#if TARGET_PC
#define FIFO_B fe10_wgpipe.u8
#else
#define FIFO_B (*(volatile u8*)0xCC008000)
#endif
static inline void Cp(Col* d, Col s) { *d = s; }
static const Col K1 = {0x55, 0x55, 0x55, 0xFF};
static const Col K2 = {0x55, 0x4F, 0x35, 0xFF};
void texturedQuadTintDraw(Quad* q) {
    Mt m1, m0;
    u8 tex[0x20];
    Col c;
    int w, h;
    int x, y;
    f32 u0, u1;
    x = q->x;
    y = q->y;
    w = q->w;
    h = q->h;
    tplGetTextureObject(q->m44, tex, q->m48);
    gfxLoadTextureObjectCached(tex, 0);
    gfxSetCurrentMatrixCached(0);
    fn_803128AC(m0, x, y, 0.0f);
    fn_80312378(q->m14, m0, m1);
    fn_80307E48(m1, 0);
    gfxSetTextureGeneratorCountCached(1);
    gfxSetTextureCoordGenCached(0, 1, 4, 0x3C);
    gfxSetCombinerStageCountCached(3);
    if (q->m4c == 1) Cp(&c, K1);
    else if (q->m4c == 2) Cp(&c, K2);
    fn_80306DDC(1, c);
    fn_80306FD8(1, 0, 0, 0, 3);
    fn_80306FD8(2, 1, 1, 1, 3);
    fn_80306FD8(3, 2, 2, 2, 3);
    gfxSetCombinerOrderCached(0, 0, 0, 255);
    gfxSetCombinerSwapModeCached(0, 0, 1);
    gfxSetCombinerColorOpCached(0, 0, 0, 0, 1, 0);
    gfxSetCombinerAlphaOpCached(0, 0, 0, 0, 1, 0);
    gfxSetCombinerColorInputCached(0, 15, 2, 8, 15);
    gfxSetCombinerAlphaInputCached(0, 7, 7, 7, 4);
    gfxSetCombinerOrderCached(1, 0, 0, 255);
    gfxSetCombinerSwapModeCached(1, 0, 2);
    gfxSetCombinerColorOpCached(1, 0, 0, 0, 1, 0);
    gfxSetCombinerAlphaOpCached(1, 0, 0, 0, 1, 0);
    gfxSetCombinerColorInputCached(1, 15, 2, 8, 0);
    gfxSetCombinerAlphaInputCached(1, 7, 7, 7, 4);
    gfxSetCombinerOrderCached(2, 0, 0, 255);
    gfxSetCombinerSwapModeCached(2, 0, 3);
    gfxSetCombinerColorOpCached(2, 0, 0, 0, 1, 0);
    gfxSetCombinerAlphaOpCached(2, 0, 0, 0, 1, 0);
    gfxSetCombinerColorInputCached(2, 15, 2, 8, 0);
    gfxSetCombinerAlphaInputCached(2, 7, 7, 7, 4);
    if (q->m50 != 0) {
        u0 = 1.0f;
        u1 = 0.0f;
    } else {
        u0 = 0.0f;
        u1 = 1.0f;
    }
    fn_80304314(0x80, 0, 4);
#define VTX(a, b, s, t) FIFO_F = a; FIFO_F = b; FIFO_F = 0.0f; FIFO_B = 0xFF; FIFO_B = 0xFF; FIFO_B = 0xFF; FIFO_B = 0xFF; FIFO_F = s; FIFO_F = t
    VTX(0.0f, 0.0f, u0, 0.0f);
    VTX((f32)w, 0.0f, u1, 0.0f);
    VTX((f32)w, (f32)h, u1, 1.0f);
    VTX(0.0f, (f32)h, u0, 1.0f);
    gfxSetCombinerStageCountCached(1);
    gfxSetCombinerSwapModeCached(0, 0, 0);
    gfxSetCombinerSwapModeCached(1, 0, 0);
    gfxSetCombinerSwapModeCached(2, 0, 0);
}
}
