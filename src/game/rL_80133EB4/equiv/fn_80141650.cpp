#include "game/names.h"
/* symcheck: r21 review, flag was an artefact. mapCursorOverlayDraw: (a) templates `@20`/`@99` are lbl_80369934/lbl_8036991C
   (12 bytes each equal); stale float temp before matrixCopyWithoutTranslation. See docs/SCHED_REVIEW.md. */
/* mapCursorOverlayDraw (0x77C): functionally equal at `sched` level (tools/check_regs.py, round 20): same size and blocks,
 * registers differ and a few instructions are scheduled in another order inside their block. Section of
 * wip/near3.cpp, unchanged. Moved instructions (checked with tools/equiv/dd.py, all independent):
 *   - prologue block: the two template word loads `lwz 0(r5)`, `lwz 8(r5)` (lbl_8036991C) and one `fmuls` sit one or
 *     two slots away from the original's position between float subtractions; none feeds another moved line.
 *   - colour block (about +0x454): `lwz r4,0x30(r30)` and one `lfs` constant load swap places around byte stores to
 *     the stack colour.
 */
/* ===== mapCursorOverlayDraw: about 51 words: params must rank above t1/r1 (r19, r20), plus a few FP temporaries ===== */
#include "game/rL_80133EB4/types.h"
struct Mtx { f32 m[12]; };
struct Tex { u8 p[0x20]; };
struct Color { u8 r, g, b, a; };
struct F { Mtx mo; Mtx mq; Mtx mv; Mtx ml; Mtx mp; };
struct Ent { u8 pad[4]; u16 x4; };
#if TARGET_PC
struct Tbl { u8 pad[0x14]; FE10_P32(Ent) x14; };
#else
struct Tbl { u8 pad[0x14]; Ent* x14; };
#endif
struct Wk { u8 pad[0x30]; int x30; };
struct Obj { u8 pad[8]; u8 r, g, b, a; };
#if TARGET_PC
struct MM {
    u8 pad0[0x14];
    FE10_P32(Wk) x14;
    u8 pad18[0x64 - 0x18];
    u8 x64, x65;
    Color x66;
    u8 pad6a[0xAB - 0x6A];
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
    u8 pad18[0x64 - 0x18];
    u8 x64, x65;
    Color x66;
    u8 pad6a[0xAB - 0x6A];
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
extern FE10_PROTO ptr32<void> gMaterialTevRegisterAlloc(void);
extern FE10_PROTO int gMaterialTevRegisterInput(ptr32<const void>);
extern FE10_PROTO ptr32<void> gMaterialKonstRegisterAlloc(void);
extern FE10_PROTO ptr32<void> gMaterialKonstColourSelect(ptr32<const void>);
extern FE10_PROTO void fn_80307F10(void*, ptr32<const void>, int);
extern FE10_PROTO void gfxSetTextureCoordGenCached(ptr32<const void>, int, int, ptr32<const void>);
extern FE10_PROTO void gfxLoadTextureObjectCached(void*, ptr32<const void>);
#else
extern void* gMaterialTevStageAlloc(void);
extern void* gMaterialTexCoordAlloc(void);
extern void* gMaterialTexMapAlloc(void);
extern void* gMaterialTexMatrixAlloc(void);
extern void* gMaterialTevRegisterAlloc(void);
extern int gMaterialTevRegisterInput(void*);
extern void* gMaterialKonstRegisterAlloc(void);
extern void* gMaterialKonstColourSelect(void*);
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
#else
extern void gfxSetCombinerOrderCached(void*, void*, void*, int);
extern void gfxSetCombinerColorOpCached(void*, int, int, int, int, void*);
extern void gfxSetCombinerColorInputCached(void*, int, int, int, int);
extern void gfxSetCombinerAlphaOpCached(void*, int, int, int, int, void*);
extern void gfxSetCombinerAlphaInputCached(void*, int, int, int, int);
#endif
#if TARGET_PC
extern FE10_PROTO void gfxSetChannelMaterialColorCached(int, fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80021958(a0, a1) gfxSetChannelMaterialColorCached(a0, *(const fe10_rgba*)(a1))  /* FE10_PROTO */
#else
extern void gfxSetChannelMaterialColorCached(int, Color*);
#endif
extern f32 lerpPingPongFloat(int, int, f32, f32);
extern f32 lerpFloat(f32, f32, f32, f32);
#if TARGET_PC
extern FE10_PROTO void fn_80306EA0(ptr32<const void>, fe10_rgba);   /* Aurora GXSetTevKColor: colour by value */
extern FE10_PROTO void gfxSetCombinerKColorSelCached(ptr32<const void>, ptr32<const void>);
#else
extern void fn_80306EA0(void*, Color*);
extern void gfxSetCombinerKColorSelCached(void*, void*);
#endif
extern void gMaterialCullModeSet(void*, void*);
extern void drawTevInputsSetup(void*, void*, void*);

static inline void View(MM* mm, F* f, Vec u, Vec t, Vec e) {
    matrixCopyWithoutTranslation(mm->xe4, &f->mv);
    fn_80312DB4(mm->xe4, &e, &e);
    fn_80312DB4(mm->xe4, &t, &t);
    fn_80312DB4(&f->mv, &u, &u);
    fn_80312AC0(&f->mo, &e, &u, &t);
}
static inline const Vec& T(Vec& t, f32 x, f32 z) { *(int*)&t.x = 0; *(int*)&t.y = 0; *(int*)&t.z = 0; t.x = x; t.z = z; return t; }
static inline Vec Up1() { Vec u = {0.0f, 0.0f, -1.0f}; return u; }
static inline void SetK(Color c) { gfxSetChannelMaterialColorCached(4, &c); }

static inline Color GetC1(MM* mm) { Color k = mm->x66; return k; }
static inline Color GetC2(MM* mm) { return GetC1(mm); }
static inline void Set0(void* v, Color c) {
#if TARGET_PC
    fn_80306EA0(v, *(fe10_rgba*)&c);
#else
    fn_80306EA0(v, &c);
#endif
}
static inline void Set1(void* v, Color* c) { Set0(v, *c); }
static inline void Set2(void* v, Color* c) { Set1(v, c); }
void mapCursorOverlayDraw(Obj* a0, void* b0, Tbl* c0, void* d0) {
    F f;
    Tex tex;
    Color col;
/*P*/
    void* t1;
    void* g2;
    Wk* w;
    void* r2;
    void* t3;
    int k2;
    void* v3;
    void* g1;
    void* t2;
    void* u3;
    void* h4;
    int k1;
    void* h1;
    void* h2;
    void* q;
    void* g4;
    void* t4;
    int n;
    Obj* a2;
    void* b2;
    Tbl* c2;
    void* d2;
    MM* mm;
    int ka;
    int v;
    void* r1;
/*E*/
    a2 = a0; b2 = b0; c2 = c0; d2 = d0;
    mm = sceneryRootGet();
    if (mm == 0) return;
    w = mm->x14;
    if (w == 0) return;
    gModelBoneMatrixBuild(&f.ml);
    f32 k5 = 5.0f * mm->scale;
    f32 y; f32 s; f32 z; f32 x; z = 0x40 - mm->xac; x = 0x40 - mm->xab; z = k5 * z; s = 64.0f * k5; x = k5 * x;
    y = s;
    {
        Vec t;
        Vec e = {0.0f, 1.0f, 0.0f};
        e.x = x;
        e.z = z;
        View(mm, &f, Up1(), T(t, x, z), e);
    }
    if (mm->xcc) { f32 k = -1.0f; y = s * k; }
    fn_80312D2C(&f.mq, -s, s, -y, y, 0.5f, 0.5f, 0.5f, 0.5f);
    fn_80312378(&f.mo, &f.ml, &f.mo);
    fn_80312378(&f.mq, &f.mo, &f.mp);
    col.r = a2->r * 255 / 128;
    col.g = a2->g * 255 / 128;
    col.b = a2->b * 255 / 128;
    col.a = a2->a * 255 / 255;
    SetK(col);
    n = c2->x14->x4;
    tplGetTextureObject(d2, &tex, n);
    g1 = gMaterialTexCoordAlloc();
    t1 = gMaterialTevStageAlloc();
    h1 = gMaterialTexMapAlloc();
    r1 = gMaterialTevRegisterAlloc();
    gfxLoadTextureObjectCached(&tex, h1);
    gfxSetCombinerOrderCached(t1, g1, h1, 4);
    gfxSetTextureCoordGenCached(g1, 0, 4, (void*)0x3C);
    gfxSetCombinerColorOpCached(t1, 0, 0, 0, 1, r1);
    gfxSetCombinerColorInputCached(t1, 0xF, 8, 0xA, 0xF);
    gfxSetCombinerAlphaOpCached(t1, 0, 0, 0, 1, r1);
    gfxSetCombinerAlphaInputCached(t1, 7, 7, 7, 7);
    g2 = gMaterialTexCoordAlloc();
    t2 = gMaterialTevStageAlloc();
    h2 = gMaterialTexMapAlloc();
    r2 = gMaterialTevRegisterAlloc();
    gfxLoadTextureObjectCached(&tex, h2);
    gfxSetCombinerOrderCached(t2, g2, h2, 4);
    gfxSetTextureCoordGenCached(g2, 0, 5, (void*)0x3C);
    gfxSetCombinerColorOpCached(t2, 0, 0, 0, 1, r2);
    gfxSetCombinerColorInputCached(t2, 0xF, 8, 0xA, 0xF);
    gfxSetCombinerAlphaOpCached(t2, 0, 0, 0, 1, r2);
    gfxSetCombinerAlphaInputCached(t2, 7, 7, 7, 7);
    if (mm->x64 == 1) {
        gMaterialTexCoordAlloc();
        t3 = gMaterialTevStageAlloc();
        ka = gMaterialTevRegisterInput(r2);
        v3 = gMaterialKonstRegisterAlloc();
        u3 = gMaterialKonstColourSelect(v3);
        col = GetC2(mm);
        v = lerpPingPongFloat(0x1000, w->x30, 0.0f, 255.0f);
        if (v >= 0x80) {
            v -= 0x80;
            gfxSetCombinerColorOpCached(t3, 0, 0, 0, 1, r2);
        } else {
            v = 0x80 - v;
            col.r = (int)col.r >> 1;
            col.g = (int)col.g >> 1;
            col.b = (int)col.b >> 1;
            gfxSetCombinerColorOpCached(t3, 1, 0, 0, 1, r2);
        }
        col.r = lerpFloat(0.0f, col.r, 128.0f, v);
        col.g = lerpFloat(0.0f, col.g, 128.0f, v);
        col.b = lerpFloat(0.0f, col.b, 128.0f, v);
        {
            Set2(v3, &col);
        }
        gfxSetCombinerKColorSelCached(t3, u3);
        gfxSetCombinerOrderCached(t3, (void*)0xFF, (void*)0xFF, 4);
        gfxSetCombinerColorInputCached(t3, 0xF, ka, 0xE, ka);
        gfxSetCombinerAlphaOpCached(t3, 0, 0, 0, 1, r2);
        gfxSetCombinerAlphaInputCached(t3, 7, 7, 7, 7);
    }
    q = gMaterialTexMatrixAlloc();
    fn_80307F10(&f.mp, q, 0);
    g4 = gMaterialTexCoordAlloc();
    gfxSetTextureCoordGenCached(g4, 0, 0, q);
    t4 = gMaterialTevStageAlloc();
    h4 = gMaterialTexMapAlloc();
    k1 = gMaterialTevRegisterInput(r1);
    k2 = gMaterialTevRegisterInput(r2);
    tplGetTextureObject(d2, &tex, n + 1);
    gfxLoadTextureObjectCached(&tex, h4);
    gfxSetCombinerOrderCached(t4, g4, h4, 4);
    gfxSetCombinerColorOpCached(t4, 0, 0, 0, 1, 0);
    gfxSetCombinerColorInputCached(t4, k1, k2, 8, 0xF);
    gfxSetCombinerAlphaOpCached(t4, 0, 0, 0, 1, 0);
    gfxSetCombinerAlphaInputCached(t4, 7, 7, 7, 6);
    gMaterialCullModeSet(a2, b2);
    drawTevInputsSetup(a2, b2, c2);
}
}

