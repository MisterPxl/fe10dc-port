#include "game/names.h"
/* eventArrowDraw: trail ribbon and arrow head draw. */
#include "game/rF_8017F400/types.h"
#if TARGET_PC
#include "fe10/wgpipe.h" /* host: pipe stores go to the GX layer without a store fault */
#endif
extern "C" {
typedef struct Trail { u8 r, g, b, a; u8 pad4[2]; s16 x6; u8 count; u8 pad9; s16 n; f32 xc; u8 pad10[0x220 - 0x10]; Vec pts[(0x1a38 - 0x220) / 12]; Vec dirs[1]; } Trail;
union WG { volatile u8 u8v; volatile f32 f32v; };
#if TARGET_PC
#define GX fe10_wgpipe
#else
#define GX (*(WG*)0xCC008000)
#endif
extern void* lbl_804CB900;
extern char lbl_8036B62C[];
extern void* sheetLoad(const char*);
extern void gfxSetCullModeCached(int);
extern void fn_803128AC(f32*, f32, f32, f32);
extern f32* sharedCameraViewMtx(void);
extern void fn_80312378(f32*, f32*, f32*);
extern void fn_80307E48(f32*, int);
extern void gfxSetCurrentMatrixCached(int);
#if TARGET_PC
extern FE10_PROTO void gfxSetChannelMaterialColorCached(int, fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80021958(a0, a1) gfxSetChannelMaterialColorCached(a0, *(const fe10_rgba*)(a1))  /* FE10_PROTO */
#else
extern void gfxSetChannelMaterialColorCached(int, const GXColor*);
#endif
extern void gfxSetChannelControlCached(int, int, int, int, int, int, int);
extern void gfxSetNumChansCached(int);
extern void gfxSetCombinerStageCountCached(int);
extern void gfxSetCombinerOrderCached(int, int, int, int);
extern void gfxSetCombinerOpCached(int, int);
extern void gfxSetTextureGeneratorCountCached(int);
extern void fn_803031CC(void);
extern void fn_80302B80(int, int);
extern void fn_80303200(int, int, int, int, int);
extern f32 lerpFloat(f32, f32, f32, f32);
extern void fn_80304314(int, int, u16);
static inline void pos3(f32 x, f32 y, f32 z) { GX.f32v = x; GX.f32v = y; GX.f32v = z; }
static inline void col4(u8 r, u8 g, u8 b, u8 a) { GX.u8v = r; GX.u8v = g; GX.u8v = b; GX.u8v = a; }
static inline u8 C8(int v) { return (u8)v; }
void eventArrowDraw(Trail* t) {
    /*P*/
    Vec* pp;
    Vec* dp;
    f32 sz;
    int a;
    int i;
    int cr;
    int cg;
    int cb;
/*E*/
    f32 mtx[3][4];
    if (t->count == 0) return;
    if (0.0f == t->xc) return;
    if (t->n == 0) return;
    if (lbl_804CB900 == 0) lbl_804CB900 = sheetLoad(lbl_8036B62C);
    gfxSetCullModeCached(0);
    fn_803128AC(mtx[0], 0.0f, 0.0f, -0.01f);
    fn_80312378(sharedCameraViewMtx(), mtx[0], mtx[0]);
    fn_80307E48(mtx[0], 0);
    gfxSetCurrentMatrixCached(0);
    {
    GXColor c = { 0xff, 0xff, 0xff, 0xff };
    gfxSetChannelMaterialColorCached(4, &c);
    }
    gfxSetChannelControlCached(4, 0, 1, 1, 0, 0, 2);
    gfxSetNumChansCached(1);
    gfxSetCombinerStageCountCached(1);
    gfxSetCombinerOrderCached(0, 0xff, 0xff, 4);
    gfxSetCombinerOpCached(0, 4);
    gfxSetTextureGeneratorCountCached(0);
    fn_803031CC();
    fn_80302B80(9, 1);
    fn_80302B80(0xb, 1);
    fn_80303200(0, 9, 1, 4, 0);
    fn_80303200(0, 0xb, 1, 5, 0);
    pp = t->pts;
    sz = 0.3f;
    dp = t->dirs;
    a = t->a;
    if (t->x6 > 0) {
        f32 v = lerpFloat(255.0f, 0.0f, 30.0f, t->x6);
        a = a * v / 255.0f;
    }
    fn_80304314(0x98, 0, t->n * 2);
    for (i = 0; i < t->n; i++) {
        cr = lerpFloat(t->r, 255.0f, t->n - 1, i);
        cg = lerpFloat(t->g, 255.0f, t->n - 1, i);
        cb = lerpFloat(t->b, 255.0f, t->n - 1, i);
        pos3(dp->x * sz + pp->x, dp->y * sz + pp->y, pp->z);
        col4(cr, cg, cb, C8(a));
        pos3(pp->x - dp->x * sz, pp->y - dp->y * sz, pp->z);
        col4(cr, cg, cb, C8(a));
        pp++;
        dp++;
    }
    {
    t = (Trail*)((u8*)t + (t->n - 1) * 12);
#define q t
    fn_80304314(0x90, 0, 9);
    const f32 k = 2.0f;
#define V(X, Y) pos3(X, Y, q->pts[0].z); col4(0xff, 0xff, 0xff, a);
    V(q->dirs[0].x * sz + q->pts[0].x, q->dirs[0].y * sz + q->pts[0].y)
    V(q->pts[0].x - q->dirs[0].x * sz, q->pts[0].y - q->dirs[0].y * sz)
    V(q->pts[0].x + k * (q->dirs[0].y * sz), q->pts[0].y - k * (q->dirs[0].x * sz))
    V(q->pts[0].x - q->dirs[0].x * sz, q->pts[0].y - q->dirs[0].y * sz)
    V(q->pts[0].x - k * (q->dirs[0].x * sz), q->pts[0].y - k * (q->dirs[0].y * sz))
    V(q->pts[0].x + k * (q->dirs[0].y * sz), q->pts[0].y - k * (q->dirs[0].x * sz))
    V(q->dirs[0].x * sz + q->pts[0].x, q->dirs[0].y * sz + q->pts[0].y)
    V(q->pts[0].x + k * (q->dirs[0].y * sz), q->pts[0].y - k * (q->dirs[0].x * sz))
    V(q->pts[0].x + k * (q->dirs[0].x * sz), q->pts[0].y + k * (q->dirs[0].y * sz))
    }
}
}
