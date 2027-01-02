#include "game/names.h"
#if TARGET_PC
#include "fe10/effect_replay.h"
#endif
/* symcheck: r21 review, flag was an artefact. rainEffectDraw: (a) stale r6/r7 before gfxSetChannelMaterialColorCached (reads r3, r4). See
   docs/SCHED_REVIEW.md. */
/* rainEffectDraw (0x858): functionally equal at `sched` level (tools/check_regs.py, round 20): same size and blocks,
 * registers differ and a few instructions are scheduled in another order inside their block. Section of
 * wip/near3.cpp, unchanged. Moved instructions (checked with tools/equiv/dd.py, all independent):
 *   - `lwz r19,0x40(r29)` one slot later (between `mullw` and `slwi` that don't use it);
 *   - the vertex countdown `subi r12,r12,1` runs at the start of the fourth-vertex block instead of its end (r12 is
 *     not read in between; the block only writes the GX FIFO);
 *   - colour block after gfxSetNumChansCached: the three `lbz` loads of lbl_804CE0D4 bytes, `slwi r,r28,5`, the `subi` of the
 *     0x80808081 constant and one `stb` to the stack colour are interleaved differently.
 */
/* ===== rainEffectDraw: about 62 words: volatile registers in the frame loop, and subi r12 belongs in the 4th vertex ===== */
#include "game/rL_80133EB4/types.h"
#if TARGET_PC
#include "fe10/calm.h"   /* decoration keeps its tempo in turbo */
#endif
#if TARGET_PC
#include "fe10/wgpipe.h" /* host: pipe stores go to the GX layer without a store fault */
#endif
struct Mtx { f32 m[12]; };
struct Tex { u8 p[0x20]; };
struct Color { u8 r, g, b, a; };
struct Part { s16 x, y, z; };
struct Ent { f32 rot, y; };
struct WP {
    u8 pad[0x32]; u8 x32; u8 pad33; u8 x34; u8 pad35[0x54 - 0x35];
    f32 x54, x58, x5c, x60, x64, x68;
};
#if TARGET_PC
struct RP { u8 pad[0x31]; s8 x31; u8 x32; u8 pad33; u16 x34, x36; u8 pad38[4]; FE10_P32(void) x3c; FE10_P32(Part) x40; FE10_P32(void) x44; FE10_P32(Ent) x48; };
#else
struct RP { u8 pad[0x31]; s8 x31; u8 x32; u8 pad33; u16 x34, x36; u8 pad38[4]; void* x3c; Part* x40; void* x44; Ent* x48; };
#endif
struct MM { u8 pad[0xE4]; u8 xe4[0x30]; };
union Fifo { volatile s16 s; volatile u8 b; };
#if TARGET_PC
#define FIFO fe10_wgpipe
#else
#define FIFO (*(Fifo*)0xCC008000)
#endif
extern "C" {
extern u8 lbl_80386540[];
#if TARGET_PC
extern int fe10_rain_slot;   /* fn_80146554.cpp */
#endif
extern WP* procFindByScript(void*);
extern void tplGetTextureObject(void*, void*, int);
extern u32 gameTimeCounterGet(void);
extern MM* sceneryRootGet(void);
extern void fn_80312344(void*, void*);
extern void fn_80312318(void*);
extern void fn_8031292C(void*, f32, f32, f32);
extern void fn_803128AC(void*, f32, f32, f32);
extern void fn_80312378(void*, void*, void*);
extern void fn_80312654(void*, int, f32);
extern void* sharedCameraViewMtx(void);
extern void fn_80307E48(void*, int);
extern void gfxSetCurrentMatrixCached(int);
extern void fn_803031CC(void);
extern void fn_80302B80(int, int);
extern void fn_80303200(int, int, int, int, int);
extern void gfxSetTextureGeneratorCountCached(int);
extern void gfxSetTextureCoordGenCached(int, int, int, int);
extern void gfxLoadTextureObjectCached(void*, int);
extern void gfxSetNumChansCached(int);
extern void gfxSetChannelControlCached(int, int, int, int, int, int, int);
extern void gfxSetCombinerStageCountCached(int);
extern void gfxSetCombinerOrderCached(int, int, int, int);
extern void gfxSetCombinerOpCached(int, int);
extern void gfxSetBlendModeCached(int, int, int, int);
extern void gfxSetDepthModeCached(int, int, int);
extern void gfxSetCullModeCached(int);
extern void fn_80304314(int, int, int);
extern void fn_803035E4(int, void*, int);
#if TARGET_PC
extern FE10_PROTO void gfxSetChannelMaterialColorCached(int, fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80021958(a0, a1) gfxSetChannelMaterialColorCached(a0, *(const fe10_rgba*)(a1))  /* FE10_PROTO */
#else
extern void gfxSetChannelMaterialColorCached(int, Color*);
#endif
#if TARGET_PC
extern FE10_PROTO void gfxSetChannelAmbientColorCached(int, fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_800218A8(a0, a1) gfxSetChannelAmbientColorCached(a0, *(const fe10_rgba*)(a1))  /* FE10_PROTO */
#else
extern void gfxSetChannelAmbientColorCached(int, Color*);
#endif
extern void fn_80304538(int, int);
extern Color lbl_804CE0D4;
extern Color lbl_804CE0D8;
static inline void V(Part* e, int dx, int dz, u8 ca, u8 s, u8 t) {
    int x = e->x + dx;
    int z = e->z + dz;
    s16 y = e->y;
    FIFO.s = x; FIFO.s = y; FIFO.s = z;
    FIFO.b = 0xFF; FIFO.b = 0xFF; FIFO.b = 0xFF; FIFO.b = ca;
    FIFO.b = s; FIFO.b = t;
}
static inline void SetK(Color c) { gfxSetChannelMaterialColorCached(4, &c); }
static inline void SetC(Color c) { gfxSetChannelAmbientColorCached(4, &c); }

static inline void Quad(Part* e, int i, int sz, u8 ca) { for (; i >= 0; i--, e++) { V(e, -sz, -sz, ca, 0, 0); V(e, sz, -sz, ca, 1, 0); V(e, sz, sz, ca, 1, 1); V(e, -sz, sz, ca, 0, 1); } }
void rainEffectDraw(RP* p) {
    Mtx mB;
    Mtx mR;
    Mtx mG;
    Mtx mF;
    Mtx mE;
    Mtx mC;
    Mtx mD;
    Tex tex;
/*P*/
    int a;
    int b;
    int c;
    int dx;
    int dz;
    int al;
    int fr;
    int n;
    int n2;
    s16 sz;
    Ent* en;
    int j;
    int k;
    int cnt;
    WP* w;
/*E*/
    w = procFindByScript(lbl_80386540);
    if (w == 0) return;
    a = w->x54;
    b = w->x58;
    c = w->x5c;
    dx = w->x60 - w->x54;
    dz = w->x68 - w->x5c;
    al = w->x34;
    tplGetTextureObject(p->x3c, &tex, 7);
#if TARGET_PC
    /* The original's frame counter is one further here than in the update. The calm counter is not
       always: the step of the next frame is already set. So count from the block written last. */
    fr = (fe10_rain_slot + 1) & 7;
#else
    fr = gameTimeCounterGet() & 7;
#endif
    n = p->x34;
    n2 = p->x36;
    cnt = p->x32;
    switch (w->x32) {
    case 0:
        fn_80312344(sceneryRootGet()->xe4, &mG);
        break;
    default:
        fn_80312318(&mG);
        break;
    }
    fn_8031292C(&mB, p->x31, p->x31, p->x31);
    fn_80312378(&mG, &mB, &mB);
    fn_80312378(sharedCameraViewMtx(), &mB, &mB);
    fn_8031292C(&mC, 0.00390625f, -0.00390625f, 0.00390625f);
    fn_803128AC(&mD, a, b, c);
    fn_80312378(&mD, &mC, &mE);
    fn_80312378(&mB, &mE, &mE);
    fn_80307E48(&mE, 0);
    gfxSetCurrentMatrixCached(0);
    fn_803031CC();
    fn_80302B80(9, 1);
    fn_80302B80(0xB, 1);
    fn_80302B80(0xD, 1);
    fn_80303200(0, 9, 1, 3, 0);
    fn_80303200(0, 0xB, 1, 5, 0);
    fn_80303200(0, 0xD, 1, 0, 0);
    gfxSetTextureGeneratorCountCached(1);
    gfxSetTextureCoordGenCached(0, 1, 4, 0x3C);
    gfxLoadTextureObjectCached(&tex, 0);
    gfxSetNumChansCached(1);
    gfxSetChannelControlCached(4, 0, 1, 1, 0, 0, 2);
    gfxSetCombinerStageCountCached(1);
    gfxSetCombinerOrderCached(0, 0, 0, 4);
    gfxSetCombinerOpCached(0, 0);
    gfxSetBlendModeCached(1, 4, 5, 0);
    gfxSetDepthModeCached(1, 3, 0);
    gfxSetCullModeCached(0);
#if TARGET_PC
    fe10_weather_begin(FE10_WEATHER_SPLASH, p, p->x40, fr);
#endif
    fn_80304314(0x80, 0, (u16)(n * 0x20));
    for (k = 7; k >= 0; k--) {
        u8 ca = al * (u8)(0xFF - k * 0x1F) / 0xFF; Part* e = p->x40 + n * fr; sz = (k + 1) * 4;
        for (int i = n - 1; i >= 0; i--) { V(e, -sz, -sz, ca, 0, 0); V(e, sz, -sz, ca, 1, 0); V(e, sz, sz, ca, 1, 1); V(e, -sz, sz, ca, 0, 1); e++; }
        fr = (fr + 1) & 7;
    }
#if TARGET_PC
    fe10_effect_end();
#endif
    fn_803031CC();
    fn_80302B80(9, 3);
    fn_80303200(0, 9, 1, 3, 0);
    fn_803035E4(9, p->x44, 6);
    gfxSetNumChansCached(1);
    {
        int aa = al * 0x20 / 0xFF;
        {
        Color p1;
        Color m1 = lbl_804CE0D4;
        m1.a = aa;
        *(u32*)&p1 = *(u32*)&m1;
        gfxSetChannelMaterialColorCached(4, &p1);
        }
        {
        Color p2;
        Color m2 = lbl_804CE0D8;
        m2.a = aa;
        *(u32*)&p2 = *(u32*)&m2;
        gfxSetChannelAmbientColorCached(4, &p2);
        }
    }
    gfxSetChannelControlCached(4, 0, 0, 0, 0, 0, 2);
    gfxSetTextureGeneratorCountCached(0);
    gfxSetCombinerStageCountCached(1);
    gfxSetCombinerOrderCached(0, 0, 0xFF, 4);
    gfxSetCombinerOpCached(0, 4);
    en = p->x48;
    fn_8031292C(&mC, 0.00390625f, -0.00390625f, 0.00390625f);
    fn_803128AC(&mF, -(dx / 2.0f), 0.0f, -(dz / 2.0f));
    fn_803128AC(&mG, dx / 2.0f, 0.0f, dz / 2.0f);
    fn_80304538(6, 0);
    for (j = 0; j < cnt; j++, en++) {
        if (!(en->y < 0.0f)) {
            fn_803128AC(&mD, a, b + en->y, c);
            fn_80312654(&mR, 0x59, 0.017453292f * en->rot);
            fn_80312378(&mF, &mC, &mE);
            fn_80312378(&mR, &mE, &mE);
            fn_80312378(&mG, &mE, &mE);
            fn_80312378(&mD, &mE, &mE);
            fn_80312378(&mB, &mE, &mE);
#if TARGET_PC
            fe10_weather_begin(FE10_WEATHER_STREAK, p, en, en->y);
#endif
            fn_80307E48(&mE, 0);
            gfxSetCurrentMatrixCached(0);
            fn_80304314(0xA8, 0, (u16)(n2 * 2));
            for (int q = n2 * 2 - 1; q >= 0; q--) FIFO.s = q;
#if TARGET_PC
            fe10_effect_end();
            en->y -= fe10_calm_tick();
#else
            en->y -= 1.0f;
#endif
        }
    }
}
}

