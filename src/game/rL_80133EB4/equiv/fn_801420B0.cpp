#include "game/names.h"
/* symcheck: r21 review, flag was an artefact. mapProjectedLayersMaterialSetup: (a) `...data.0` is lbl_80369910 (0x78 bytes equal);
   other blocks: stale f1-f5 before matrixCopyWithoutTranslation (reads r3, r4); stack bytes equal. See docs/SCHED_REVIEW.md. */
/* mapProjectedLayersMaterialSetup (0xB94): functionally equal at `sched` level (tools/check_regs.py, round 20). New this round.
 * Draws a map-model layer by texture projection in up to three passes (names guessed): pass 1 and 2 project the
 * two scrolling layers (offsets animated through gAnimSampleTexTransU, scaled by the work object's x34), pass 3 (only when
 * mm->x55 != 0 and the table has more than one entry) projects the map-origin layer with one of four TEV set-ups.
 * Sibling of mapCursorOverlayDraw (same projection block, same helpers).
 *
 * Moved instructions (tools/equiv/dd.py): only inside the three long straight-line blocks that build the eye /
 * target / up vectors (float multiplies, `fneg`, template word loads and the stack stores/copies of e, t, u), at
 * instructions 153-202, 336-378 and 485-536 of 741. Every moved store goes to its own stack slot and each slot is read back only after its store in
 * both versions; the rest of the function (all 100 calls and their arguments) is in the original order.
 *
 * Caveats a port must undo:
 *   - The ten vectors below are non-const file statics so that the compiler neither drops the unused ones nor
 *     reuses their words across calls. In the original they are compiler-made templates of local initialisers in
 *     .rodata (`Vec e = {0,1,0};` and so on); with local initialisers this file is 1 word from the original apart
 *     from the pool offsets (the pool then starts with this function's templates instead of the three vectors of
 *     mapWarpTextureSetup/fn_80141650 that come first in the real translation unit). sE0, sU0, sU1, sU2 belong to those
 *     other functions and are here only to keep the real offsets.
 *   - PROJ is a macro with explicit copies of t and e because that reproduces the stack layout (t, e, u, t copy,
 *     e copy per pass); the source most likely passes the vectors by value to an inline (see `View` in
 *     equiv/fn_80141650.cpp). `View` in this file is unused.
 *   - T() zeroes the vector through int stores, a codegen device from the sibling's draft.
 */
#include "game/rL_80133EB4/types.h"
struct Mtx { f32 m[12]; };
struct Tex { u8 p[0x20]; };
struct Color { u8 r, g, b, a; };
struct F3 { Mtx mo3; Mtx mq3; Mtx mv3; Mtx mo2; Mtx mq2; Mtx mv2; Mtx mo1; Mtx mq1; Mtx mv1; Mtx ml; Mtx mp; };
struct Ent { u8 pad[4]; u16 x4; };
#if TARGET_PC
struct Tbl { u8 pad[6]; u8 x6; u8 pad7[0x14 - 7]; FE10_P32(Ent) x14; };
#else
struct Tbl { u8 pad[6]; u8 x6; u8 pad7[0x14 - 7]; Ent* x14; };
#endif
struct Wk { u8 pad[0x34]; f32 x34; };
struct Obj { u8 pad[8]; u8 r, g, b, a; u8 padc[0x81 - 0xC]; s8 x81; };
#if TARGET_PC
struct MM {
    u8 pad0[0x14];
    FE10_P32(Wk) x14;
    u8 pad18[0x54 - 0x18];
    u8 x54, x55;
    u8 pad56[0x60 - 0x56];
    u8 x60;
    u8 pad61[0xAB - 0x61];
    s8 xab, xac;
    u8 pad[0xCC - 0xAD];
    u8 xcc;
    u8 padcd[0xD0 - 0xCD];
    f32 scale;
    u8 padd4[0xE4 - 0xD4];
    u8 xe4[0x30];
};
#else
struct MM {
    u8 pad0[0x14];
    Wk* x14;
    u8 pad18[0x54 - 0x18];
    u8 x54, x55;
    u8 pad56[0x60 - 0x56];
    u8 x60;
    u8 pad61[0xAB - 0x61];
    s8 xab, xac;
    u8 pad[0xCC - 0xAD];
    u8 xcc;
    u8 padcd[0xD0 - 0xCD];
    f32 scale;
    u8 padd4[0xE4 - 0xD4];
    u8 xe4[0x30];
};
#endif
extern "C" {
extern MM* sceneryRootGet(void);
extern void* gActorOwnerClip(Obj*);
extern u8* gLightGetArray(int);
extern u8* gLightAt(int);
extern void gfxSetNumChansCached(int);
extern void gfxSetChannelControlCached(int, int, int, int, int, int, int);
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
extern void gLightsUpload(u8*);
extern void gAnimSampleTexTransU(f32, void*, int, f32*);
extern void matrixCopyWithoutTranslation(void*, void*);
extern void fn_80312DB4(void*, Vec*, Vec*);
extern void fn_80312378(void*, void*, void*);
extern void fn_80312AC0(void*, Vec*, Vec*, Vec*);
extern void fn_80312D2C(void*, f32, f32, f32, f32, f32, f32, f32, f32);
extern void gModelBoneMatrixBuild(void*);
#if TARGET_PC
extern FE10_PROTO ptr32<void> gMaterialTevStageAlloc(void);
extern FE10_PROTO ptr32<void> gMaterialTexCoordAlloc(void);
extern FE10_PROTO ptr32<void> gMaterialTexMapAlloc(void);
extern FE10_PROTO ptr32<void> gMaterialTexMatrixAlloc(void);
extern FE10_PROTO ptr32<void> gMaterialKonstRegisterAlloc(void);
extern FE10_PROTO ptr32<void> gMaterialKonstAlphaSelect(ptr32<const void>);
extern FE10_PROTO void fn_80307F10(void*, ptr32<const void>, int);
extern FE10_PROTO void gfxSetTextureCoordGenCached(ptr32<const void>, int, int, ptr32<const void>);
extern FE10_PROTO void gfxLoadTextureObjectCached(void*, ptr32<const void>);
#else
extern void* gMaterialTevStageAlloc(void);
extern void* gMaterialTexCoordAlloc(void);
extern void* gMaterialTexMapAlloc(void);
extern void* gMaterialTexMatrixAlloc(void);
extern void* gMaterialKonstRegisterAlloc(void);
extern void* gMaterialKonstAlphaSelect(void*);
extern void fn_80307F10(void*, void*, int);
extern void gfxSetTextureCoordGenCached(void*, int, int, void*);
extern void gfxLoadTextureObjectCached(void*, void*);
#endif
extern void tplGetTextureObject(void*, void*, int);
#if TARGET_PC
extern FE10_PROTO void gfxSetCombinerOrderCached(ptr32<const void>, ptr32<const void>, ptr32<const void>, int);
extern FE10_PROTO void gfxSetCombinerColorOpCached(ptr32<const void>, int, int, int, int, ptr32<const void>);
extern FE10_PROTO void gfxSetCombinerColorInputCached(ptr32<const void>, int, int, int, int);
extern FE10_PROTO void gfxSetCombinerAlphaOpCached(ptr32<const void>, int, int, int, int, ptr32<const void>);
extern FE10_PROTO void gfxSetCombinerAlphaInputCached(ptr32<const void>, int, int, int, int);
extern FE10_PROTO void gfxSetCombinerKAlphaSelCached(ptr32<const void>, ptr32<const void>);
#else
extern void gfxSetCombinerOrderCached(void*, void*, void*, int);
extern void gfxSetCombinerColorOpCached(void*, int, int, int, int, void*);
extern void gfxSetCombinerColorInputCached(void*, int, int, int, int);
extern void gfxSetCombinerAlphaOpCached(void*, int, int, int, int, void*);
extern void gfxSetCombinerAlphaInputCached(void*, int, int, int, int);
extern void gfxSetCombinerKAlphaSelCached(void*, void*);
#endif
extern f32 cameraViewTiltFactor(void);
extern f32 lerpFloat(f32, f32, f32, f32);
#if TARGET_PC
extern FE10_PROTO void fn_80306EA0(ptr32<const void>, fe10_rgba);   /* Aurora GXSetTevKColor: colour by value */
#else
extern void fn_80306EA0(void*, Color*);
#endif
extern void mapWarpTextureSetup(void*);
extern void gMaterialCullModeSet(void*, void*);

/* This translation unit's .rodata from lbl_80369910 on (real values, checked against the DOL; the function
 * addresses them from one base register, so the offsets must be right). See the caveat in the header. */
static Vec sE0 = {0.0f, 1.0f, 0.0f};   /* +0x00, mapWarpTextureSetup */
static Vec sE = {0.0f, 1.0f, 0.0f};    /* +0x0C, eye template, also mapCursorOverlayDraw */
static Vec sU0 = {0.0f, 0.0f, -1.0f};  /* +0x18, mapWarpTextureSetup */
static Vec sU1 = {0.0f, 0.0f, -1.0f};  /* +0x24, mapCursorOverlayDraw */
static Vec sU2 = {0.0f, 0.0f, -1.0f};  /* +0x30 */
static Vec sS1 = {1.0f, 0.5f, 0.0f};   /* +0x3C */
static Vec sS2 = {0.5f, 1.0f, 0.0f};   /* +0x48 */
static Vec sU3 = {0.0f, 0.0f, -1.0f};  /* +0x54 */
static Vec sU4 = {0.0f, 0.0f, -1.0f};  /* +0x60 */
static Vec sU5 = {0.0f, 0.0f, -1.0f};  /* +0x6C */

static inline void View(MM* mm, Mtx* mv, Mtx* mo, Vec u, Vec t, Vec e) {
    matrixCopyWithoutTranslation(mm->xe4, mv);
    fn_80312DB4(mm->xe4, &e, &e);
    fn_80312DB4(mm->xe4, &t, &t);
    fn_80312DB4(mv, &u, &u);
    fn_80312AC0(mo, &e, &u, &t);
}
static inline const Vec& T(Vec& t, f32 x, f32 z) { *(int*)&t.x = 0; *(int*)&t.y = 0; *(int*)&t.z = 0; t.x = x; t.z = z; return t; }
#define PROJ(MV, MO, U, X, Z) { \
    Vec t; \
    Vec e = sE; \
    e.x = X; \
    e.z = Z; \
    T(t, X, Z); \
    Vec u = U; \
    Vec tc = t; \
    Vec ec = e; \
    matrixCopyWithoutTranslation(mm->xe4, MV); \
    fn_80312DB4(mm->xe4, &ec, &ec); \
    fn_80312DB4(mm->xe4, &tc, &tc); \
    fn_80312DB4(MV, &u, &u); \
    fn_80312AC0(MO, &ec, &u, &tc); \
}
static inline void SetK(Color c) { gfxSetChannelMaterialColorCached(4, &c); }
static inline void SetA(Color c) { gfxSetChannelAmbientColorCached(4, &c); }
static inline void Set0(void* v, Color c) {
#if TARGET_PC
    fn_80306EA0(v, *(fe10_rgba*)&c);
#else
    fn_80306EA0(v, &c);
#endif
}

void mapProjectedLayersMaterialSetup(Obj* a, void* b, Tbl* c, void* d) {
    F3 f;
    Tex tex;
    Color col;
    MM* mm;
    Wk* w;
    void* an;
    u8* m;
    int n;
    f32 k5;
    f32 s;
    f32 y;
    mm = sceneryRootGet();
    if (mm == 0) return;
    w = mm->x14;
    if (w == 0) return;
    an = gActorOwnerClip(a);
    {
        if (a->x81 < 0) m = gLightGetArray(a->x81);
        else m = gLightAt(a->x81);
    }
    Vec sc = sS1;
    Vec sc2 = sS2;
    f32 r = 3.2f;
    n = c->x14->x4;
    gfxSetNumChansCached(1);
    gfxSetChannelControlCached(0, 1, 0, 0, 1, 2, 2);
    gfxSetChannelControlCached(2, 0, 0, 0, 0, 2, 2);
    col.r = a->r * 255 / 128;
    col.g = a->g * 255 / 128;
    col.b = a->b * 255 / 128;
    col.a = a->a * 255 / 255;
    SetK(col);
    SetA(*(Color*)(m + 2));
    gLightsUpload(m);
    gModelBoneMatrixBuild(&f.ml);
    if (an) {
        gAnimSampleTexTransU(0.0f, an, 0, &sc.x);
        gAnimSampleTexTransU(1.0f, an, 0, &sc.y);
        gAnimSampleTexTransU(2.0f, an, 0, &sc2.x);
        gAnimSampleTexTransU(3.0f, an, 0, &sc2.y);
    }
    {
        f32 k = w->x34;
        sc.x *= k;
        sc.y *= k;
        sc2.x *= k;
        sc2.y *= k;
    }
    k5 = 5.0f * mm->scale;
    {
        f32 x = -sc.x * k5;
        f32 z = -sc.y * k5;
        s = r * k5;
        y = s;
        PROJ(&f.mv1, &f.mo1, sU3, x, z)
    }
    if (mm->xcc) y = s * -1.0f;
    fn_80312D2C(&f.mq1, -s, s, -y, y, 0.5f, 0.5f, 0.5f, 0.5f);
    fn_80312378(&f.mo1, &f.ml, &f.mo1);
    fn_80312378(&f.mq1, &f.mo1, &f.mp);
    {
        void* q = gMaterialTexMatrixAlloc();
        fn_80307F10(&f.mp, q, 0);
        void* g = gMaterialTexCoordAlloc();
        void* t = gMaterialTevStageAlloc();
        void* h = gMaterialTexMapAlloc();
        tplGetTextureObject(d, &tex, n);
        gfxLoadTextureObjectCached(&tex, h);
        gfxSetTextureCoordGenCached(g, 0, 0, q);
        gfxSetCombinerOrderCached(t, g, h, 4);
        {
            u32 al = mm->x54;
            col.a = al;
            if (al < 0xFF) {
                col.a = lerpFloat(al, 0.8f * al, 1.0f, cameraViewTiltFactor());
            }
        }
        void* v = gMaterialKonstRegisterAlloc();
        void* u = gMaterialKonstAlphaSelect(v);
        Set0(v, col);
        gfxSetCombinerKAlphaSelCached(t, u);
        gfxSetCombinerColorInputCached(t, 0xF, 8, 0xA, 0xF);
        gfxSetCombinerColorOpCached(t, 0, 0, 0, 1, 0);
        gfxSetCombinerAlphaInputCached(t, 7, 7, 7, 6);
        gfxSetCombinerAlphaOpCached(t, 0, 0, 0, 1, 0);
        if (mm->x60 & 1) mapWarpTextureSetup(t);
    }
    {
        f32 x = -sc2.x * k5;
        f32 z = -sc2.y * k5;
        s = r * k5;
        y = s;
        PROJ(&f.mv2, &f.mo2, sU4, x, z)
    }
    s *= -1.0f;
    if (mm->xcc) y *= -1.0f;
    fn_80312D2C(&f.mq2, -s, s, -y, y, 0.5f, 0.5f, 0.5f, 0.5f);
    fn_80312378(&f.mo2, &f.ml, &f.mo2);
    fn_80312378(&f.mq2, &f.mo2, &f.mp);
    {
        void* q = gMaterialTexMatrixAlloc();
        fn_80307F10(&f.mp, q, 0);
        void* g = gMaterialTexCoordAlloc();
        void* t = gMaterialTevStageAlloc();
        void* h = gMaterialTexMapAlloc();
        gfxLoadTextureObjectCached(&tex, h);
        gfxSetTextureCoordGenCached(g, 0, 0, q);
        gfxSetCombinerOrderCached(t, g, h, 4);
        gfxSetCombinerColorInputCached(t, 0xF, 8, 0xA, 0);
        gfxSetCombinerColorOpCached(t, 0, 0, 3, 1, 0);
        gfxSetCombinerAlphaInputCached(t, 7, 7, 7, 0);
        gfxSetCombinerAlphaOpCached(t, 0, 0, 0, 1, 0);
        if (mm->x60 & 1) mapWarpTextureSetup(t);
    }
    if (mm->x55 != 0 && c->x6 > 1) {
        {
            f32 z = 0x40 - mm->xac;
            f32 x = 0x40 - mm->xab;
            s = 64.0f * k5;
            y = s;
            z = k5 * z;
            x = k5 * x;
            PROJ(&f.mv3, &f.mo3, sU5, x, z)
        }
        if (mm->xcc) y = s * -1.0f;
        fn_80312D2C(&f.mq3, -s, s, -y, y, 0.5f, 0.5f, 0.5f, 0.5f);
        fn_80312378(&f.mo3, &f.ml, &f.mo3);
        fn_80312378(&f.mq3, &f.mo3, &f.mp);
        void* q = gMaterialTexMatrixAlloc();
        fn_80307F10(&f.mp, q, 0);
        void* g = gMaterialTexCoordAlloc();
        void* t = gMaterialTevStageAlloc();
        void* h = gMaterialTexMapAlloc();
        tplGetTextureObject(d, &tex, n + 1);
        gfxLoadTextureObjectCached(&tex, h);
        gfxSetTextureCoordGenCached(g, 0, 0, q);
        gfxSetCombinerOrderCached(t, g, h, 4);
        switch (mm->x55) {
        case 1:
            gfxSetCombinerColorInputCached(t, 0xF, 9, 0xD, 0);
            gfxSetCombinerColorOpCached(t, 0, 0, 0, 1, 0);
            gfxSetCombinerAlphaInputCached(t, 7, 4, 6, 0);
            gfxSetCombinerAlphaOpCached(t, 1, 0, 0, 1, 0);
            break;
        case 2:
            gfxSetCombinerColorInputCached(t, 0xF, 9, 0xD, 0);
            gfxSetCombinerColorOpCached(t, 0, 0, 0, 1, 0);
            gfxSetCombinerAlphaInputCached(t, 7, 7, 7, 0);
            gfxSetCombinerAlphaOpCached(t, 0, 0, 0, 1, 0);
            break;
        case 3:
            gfxSetCombinerColorInputCached(t, 0xF, 9, 0xD, 0);
            gfxSetCombinerColorOpCached(t, 1, 0, 0, 1, 0);
            gfxSetCombinerAlphaInputCached(t, 7, 7, 7, 0);
            gfxSetCombinerAlphaOpCached(t, 0, 0, 0, 1, 0);
            break;
        case 4:
            gfxSetCombinerColorInputCached(t, 0, 0xF, 9, 0xF);
            gfxSetCombinerColorOpCached(t, 0, 0, 0, 1, 0);
            gfxSetCombinerAlphaInputCached(t, 0, 7, 4, 7);
            gfxSetCombinerAlphaOpCached(t, 0, 0, 0, 1, 0);
            break;
        }
    }
    gMaterialCullModeSet(a, b);
}
}
