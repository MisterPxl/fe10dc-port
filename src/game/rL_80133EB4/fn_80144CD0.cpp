#include "game/names.h"
#include "game/rL_80133EB4/types.h"
#if TARGET_PC
#include "fe10/effect_replay.h"
#include "fe10/wgpipe.h" /* host: pipe stores go to the GX layer without a store fault */
#endif
#pragma use_lmw_stmw off
struct Mtx { f32 m[12]; };
struct Color { u8 r, g, b, a; };
#if TARGET_PC
struct Part { FE10_P32(Part) next; u8 pad4[4]; s16 age; u8 padA[2]; u8 xc; u8 padd[7]; Vec pos; };
#else
struct Part { Part* next; u8 pad4[8]; u8 xc; u8 padd[7]; Vec pos; };
#endif
#if TARGET_PC
struct PList { u8 pad[0xC]; FE10_P32(Part) head; };
#else
struct PList { u8 pad[0xC]; Part* head; };
#endif
#if TARGET_PC
struct RP { u8 pad[0x38]; FE10_P32(void) tex; FE10_P32(PList) list; };
#else
struct RP { u8 pad[0x38]; void* tex; PList* list; };
#endif
struct WP { u8 pad[0x32]; u8 x32; u8 pad33[5]; f32 x38; u8 pad3c[0x78 - 0x3C]; u8 x78, x79, x7a; };
struct MM { u8 pad0[0xD0]; f32 scale; u8 padd4[0xE4 - 0xD4]; u8 xe4[0x30]; };
union Fifo { volatile f32 f; volatile u8 b; };
#if TARGET_PC
#define FIFO fe10_wgpipe
#else
#define FIFO (*(Fifo*)0xCC008000)
#endif
extern "C" {
extern u8 lbl_80386540[];
extern MM* sceneryRootGet(void);
extern WP* procFindByScript(void*);
extern void fn_80312344(void*, void*);
extern void fn_80312318(void*);
extern void tplGetTextureObject(void*, void*, int);
extern void gfxLoadTextureObjectCached(void*, int);
extern void fn_803031CC(void);
extern void fn_80302B80(int, int);
extern void fn_80303200(int, int, int, int, int);
extern void gfxSetTextureGeneratorCountCached(int);
extern void gfxSetTextureCoordGenCached(int, int, int, int);
extern void gfxSetNumChansCached(int);
extern void gfxSetChannelControlCached(int, int, int, int, int, int, int);
extern void gfxSetCombinerStageCountCached(int);
extern void gfxSetCombinerOrderCached(int, int, int, int);
extern void gfxSetCombinerOpCached(int, int);
extern void gfxSetBlendModeCached(int, int, int, int);
extern void gfxSetDepthModeCached(int, int, int);
extern void gfxSetCullModeCached(int);
extern void* sharedCameraViewMtx(void);
extern void fn_80312378(void*, void*, void*);
extern void fn_80307E48(void*, int);
extern void gfxSetCurrentMatrixCached(int);
extern void fn_803045A0(int, int, int);
extern void fn_8030456C(u8, int);
extern void fn_80312444(void*, void*);
extern void fn_80312494(void*, void*);
extern void fn_80312DB4(void*, Vec*, Vec*);
extern void fn_80304314(int, int, int);
extern void gSceneDrawPassSet(int);

static inline Part* Next(PList* l, Part* p) { return p == 0 ? l->head : p->next; }
static inline Color Mk(u8 a, u8 b, u8 c, u8 d) { Color k; k.r = a; k.g = b; k.b = c; k.a = d; return k; }
static inline void Xf(Mtx* m, Vec* out, int n) { Vec* in; int i; in = out; for (i = 0; i < n; i++) { fn_80312DB4(m, in, out); in++; out++; } }
static inline void DrawP(Vec v, Color c) {
    fn_80304314(0xB8, 0, 1);
    FIFO.f = v.x;
    FIFO.f = v.y;
    FIFO.f = v.z;
    FIFO.b = c.r;
    FIFO.b = c.g;
    FIFO.b = c.b;
    FIFO.b = c.a;
    FIFO.f = 0.0f;
    FIFO.f = 0.0f;
}
void particlePoolDrawPoints(RP* r) {
    MM* mm = sceneryRootGet();
    if (mm == 0) return;
    WP* w = procFindByScript(lbl_80386540);
    if (w == 0) return;
    Mtx mf;
    Mtx mc;
    Mtx ma;
    Mtx m7;
    u8 tex[0x20];
    switch (w->x32) {
    case 0:
        fn_80312344(sceneryRootGet()->xe4, &mc);
        break;
    default:
        fn_80312318(&mc);
        break;
    }
    tplGetTextureObject(r->tex, tex, 6);
    gfxLoadTextureObjectCached(tex, 0);
    fn_803031CC();
    fn_80302B80(9, 1);
    fn_80302B80(0xB, 1);
    fn_80302B80(0xD, 1);
    fn_80303200(0, 9, 1, 4, 0);
    fn_80303200(0, 0xB, 1, 5, 0);
    fn_80303200(0, 0xD, 1, 4, 0);
    gfxSetTextureGeneratorCountCached(1);
    gfxSetTextureCoordGenCached(0, 1, 4, 0x3C);
    gfxSetNumChansCached(1);
    gfxSetChannelControlCached(4, 0, 1, 1, 0, 0, 2);
    gfxSetCombinerStageCountCached(1);
    gfxSetCombinerOrderCached(0, 0, 0, 4);
    gfxSetCombinerOpCached(0, 0);
    gfxSetBlendModeCached(1, 4, 5, 0);
    gfxSetDepthModeCached(1, 3, 0);
    gfxSetCullModeCached(0);
    fn_80312378(sharedCameraViewMtx(), &mc, &mf);
    fn_80307E48(&mf, 0);
    gfxSetCurrentMatrixCached(0);
    f32 s = 42.0f * w->x38;
    fn_803045A0(0, 0, 1);
    fn_8030456C(s, 5);
    Part* p = 0;
    fn_80312444(sharedCameraViewMtx(), &ma);
    fn_80312494(&mc, &m7);
    fn_80312378(&m7, &ma, &mf);
    {
f32 n; f32 z = mm->scale; f32 k = 0.125f * z; n = -k;
        Vec q[4] = {{n, n, 0.0f}, {k, n, 0.0f}, {k, k, 0.0f}, {n, k, 0.0f}};
Vec* o = q; Vec* b = o; for (int i = 0; i < 4; i++, o++, b++) { fn_80312DB4(&mf, b, o); }
    }
    while ((p = Next(r->list, p)) != 0) {
        Color c;
        c.r = w->x78;
        c.g = w->x79;
        c.b = w->x7a;
        c.a = p->xc;
#if TARGET_PC
        // particleStep advances the age at +8. It resets on pool reuse.
        fe10_weather_begin(FE10_WEATHER_POINT, r, p, p->age);
#endif
        DrawP(p->pos, c);
#if TARGET_PC
        fe10_effect_end();
#endif
    }
    fn_803045A0(0, 0, 0);
    gSceneDrawPassSet(-1);
}
}
