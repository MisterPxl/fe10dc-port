#if TARGET_PC
#include "fe10/effect_replay.h"
#endif
#include "game/names.h"
/* gParticleBillboardDraw: MATCH. `volatile C4 col` with non-volatile reads through RC keeps the colour in memory; the volatile is a device, probably not in the original. */
#include "game/rA_800068A0/types.h"
/* Particle quads with an optional directional light tint. */
extern "C" {
typedef f32 Mtx[3][4];
typedef struct Vec { f32 x, y, z; } Vec;
typedef struct C4 { u8 r, g, b, a; } C4;
typedef struct GPart { Vec pos; Vec vel; f32 x18; f32 x1C; f32 x20; f32 x24; f32 x28; u8 r, g, b, a; u8 x30[0x4C-0x30]; } GPart;
typedef struct GSeg { u8 x0[0xA]; s16 id; u8 xC[0x1C - 0xC]; u16 node; u16 count; } GSeg;
#if TARGET_PC
typedef struct GEnt { u8 x0[0xC]; FE10_P32(GPart) parts; } GEnt;
#else
typedef struct GEnt { u8 x0[0xC]; GPart* parts; } GEnt;
#endif
typedef struct GLay { u8 x0[8]; f32 x8, xC, x10, x14, x18; } GLay;
#if TARGET_PC
typedef struct GMatL { u8 x0[4]; u16 x4; u8 x6[0x14 - 6]; FE10_P32(GLay) layers; } GMatL;
#else
typedef struct GMatL { u8 x0[4]; u16 x4; u8 x6[0x14 - 6]; GLay* layers; } GMatL;
#endif
typedef struct GAnm { u32 x0; u8 x4[0x10]; int t0; int t1; } GAnm;
extern GAnm* gActorOwnerClip(u8* a);
extern void* gActorOwnerSkeleton(u8* a);
extern void* gAnimSkeletonNodeAt(void* m, u16 i);
extern int gParticleTextureStageSetup(GSeg* s, GMatL* m, void* e, GAnm* an);
extern void gfxSetCullModeCached(int);
extern void fn_803031CC(void);
extern void fn_80302B80(int, int);
extern void fn_80303200(int, int, int, int, int);
extern void fn_80304314(int, int, int);
extern void* sharedCameraViewMtx(void);
extern void fn_80307E48(const void* m, int id);
extern void gfxSetCurrentMatrixCached(int);
extern void objectLocalMatrixBuild(const void* a, void* b);
extern void fn_80312444(const void* a, void* b);
extern void matrixStripRotation(const void* a, void* b);
extern void gParticleDrawMatrixBuild(GSeg* s, void* n, void* a, void* b);
extern void* gLightAt(int);
extern u8* gLightFindByKind(void*, int);
extern void fn_80312DB4(const void* m, const Vec* a, Vec* b);
extern int gAnimSampleTexTransU(GAnm* b, int id, f32* out, f32 frame);
extern int gAnimSampleTexTransV(GAnm* b, int id, f32* out, f32 frame);
extern int gAnimSampleTexRotate(GAnm* b, int id, f32* out, f32 frame);
extern int gAnimSampleTexScaleU(GAnm* b, int id, f32* out, f32 frame);
extern int gAnimSampleTexScaleV(GAnm* b, int id, f32* out, f32 frame);
extern void fn_80312318(void* m);
extern void fn_803128AC(void* m, f32 x, f32 y, f32 z);
extern void fn_8031292C(void* m, f32 x, f32 y, f32 z);
extern void fn_80312654(void* m, int axis, f32 a);
extern void fn_80312378(const void* a, const void* b, void* c);
extern void fn_80307F10(const void* m, u32 id, u32 type);
extern void fn_80313484(const Vec* a, const Vec* b, Vec* c);
extern void fn_803134C4(const Vec* a, Vec* b);
extern f32 fn_8031354C(const void* a, const Vec* b);
#define RC (*(C4*)&col)
typedef union WG { u8 b; f32 f; } WG;
#if TARGET_PC
/* host: stores to the write-gather pipe go to the GX layer (fe10/wgpipe.h) */
#include "fe10/wgpipe.h"
#define WGPIPE fe10_wgpipe
#else
volatile WG WGPIPE : 0xCC008000;
#endif
#define WGF (WGPIPE.f)
#define WGB (WGPIPE.b)
static inline C4 mkc(const GPart* p) { C4 c; c.r = p->r; c.g = p->g; c.b = p->b; c.a = p->a; return c; }
static inline void pos3( const Vec& v) {
    f32 x, y, z;
    z = v.z;
    y = v.y;
    x = v.x;
    WGF = x;
    WGF = y;
    WGF = z;
}
static inline void col4( u8 r, u8 g, u8 b, u8 a) {
    WGB = r;
    WGB = g;
    WGB = b;
    WGB = a;
}
static inline void tex2( f32 s, f32 t) {
    WGF = s;
    WGF = t;
}
static inline void setc(C4* c, u8 a, u8 b, u8 g, u8 r) { c->r = r; c->g = g; c->b = b; c->a = a; }
void gParticleBillboardDraw(u8* a, GEnt* st, GSeg* s, GMatL* m, void* e) {
/*P*/
    GPart* p;
    u32 cr;
    GAnm* an;
    int tm;
    u8* lit;
    int j;
    Vec* pc;
    C4* pk;
    u32 cg;
    u32 cb;
    void* nd;
    GLay* l;
    int i;
/*E*/
    f32 t, sx, sy, d;
    Vec corner[6];
    Mtx q;
    Mtx view;
    Mtx inv;
    Mtx tr;
    Mtx rot33;
    Mtx rz;
    Mtx tex;
    Mtx mt;
    Mtx mr;
    Mtx ms;
    Vec w;
    C4 cols[4];
    Vec v;
    volatile C4 col;
    f32 ksy;
    f32 ksx;
    f32 kty;
    f32 ktx;
    f32 kr;
    if (m->layers == 0) return;
    p = st->parts;
    an = gActorOwnerClip(a);
    nd = gActorOwnerSkeleton(a);
    tm = gParticleTextureStageSetup(s, m, e, an);
    gfxSetCullModeCached(0);
    fn_803031CC();
    fn_80302B80(9, 1);
    fn_80302B80(0xB, 1);
    fn_80302B80(0xD, 1);
    fn_80303200(0, 9, 1, 4, 0);
    fn_80303200(0, 0xB, 1, 5, 0);
    fn_80303200(0, 0xD, 1, 4, 0);
    fn_80307E48(sharedCameraViewMtx(), 0);
    gfxSetCurrentMatrixCached(0);
    objectLocalMatrixBuild(a + 0xC, view);
    fn_80312444(sharedCameraViewMtx(), inv);
    matrixStripRotation(view, rot33);
    fn_80312378(inv, rot33, inv);
    gParticleDrawMatrixBuild(s, gAnimSkeletonNodeAt(nd, s->node), view, view);
    lit = 0;
    if (m->x4 & 0x800) {
        u8* li = gLightFindByKind(gLightAt(((s8*)a)[0x81]), 1);
        if (li != 0) {
            lit = li + 8;
        }
    }
    for (i = 0; i < s->count; i++, p++) {
        if (!(p->x18 < 0.0f) && p->a != 0) {
            if (tm != 0x3C) {
                l = m->layers;
                kr = l->x18;
                ktx = l->x8;
                kty = l->xC;
                ksx = l->x10;
                ksy = l->x14;
                if (an->x0 != 0) {
                    t = p->x1C * (f32)(an->t1 - an->t0) + (f32)an->t0;
                    gAnimSampleTexRotate(an, s->id, &kr, t);
                    gAnimSampleTexTransU(an, s->id, &ktx, t);
                    gAnimSampleTexTransV(an, s->id, &kty, t);
                    gAnimSampleTexScaleU(an, s->id, &ksx, t);
                    gAnimSampleTexScaleV(an, s->id, &ksy, t);
                }
                fn_80312318(tex);
                if (0.0f != kr) {
                    fn_803128AC(mt, -0.5f, -0.5f, 0.0f);
                    fn_80312654(mr, 0x7A, 0.017453292f * -kr);
                    fn_80312378(mr, mt, mr);
                    fn_803128AC(mt, 0.5f, 0.5f, 0.0f);
                    fn_80312378(mt, mr, tex);
                }
                if (1.0f != ksx || 1.0f != ksy) {
                    fn_803128AC(mt, 0.0f, -1.0f, 0.0f);
                    fn_8031292C(ms, ksx, ksy, 1.0f);
                    fn_80312378(ms, mt, ms);
                    fn_803128AC(mt, 0.0f, 1.0f, 0.0f);
                    fn_80312378(mt, ms, ms);
                    fn_80312378(ms, tex, tex);
                }
                if (0.0f != ktx || 0.0f != kty) {
                    fn_803128AC(mt, ktx, -kty, 0.0f);
                    fn_80312378(mt, tex, tex);
                }
                fn_80307F10(tex, tm, 1);
            }
            fn_80312DB4(view, &p->pos, &w);
            fn_803128AC(tr, w.x, w.y, w.z);
            fn_80312378(tr, inv, q);
            if (0.0f != p->x28) {
                fn_80312654(rz, 0x7A, 0.017453292f * p->x28);
                fn_80312378(q, rz, q);
            }
            sx = 0.5f * p->x20;
            sy = 0.5f * p->x24;
            RC = *(C4*)&p->r;
            v.x = -sx;
            v.y = -sy;
            v.z = 0.0f;
            fn_80312DB4(q, &v, &corner[0]);
            v.x = sx;
            v.z = 0.0f;
            v.y = -sy;
            fn_80312DB4(q, &v, &corner[1]);
            v.x = sx;
            v.y = sy;
            v.z = 0.0f;
            fn_80312DB4(q, &v, &corner[2]);
            v.y = sy;
            v.z = 0.0f;
            v.x = -sx;
            fn_80312DB4(q, &v, &corner[3]);
#if TARGET_PC
            fe10_particle_begin(a, s, p, p->x18);
#endif
            fn_80304314(0x80, 0, 4);
            if (lit != 0) {
#define center corner[4]
#define dir corner[5]
                pc = corner;
                pk = cols;
                cg = col.g;
                cb = col.b;
                center.x = 0.25f * (corner[3].x + (corner[2].x + (corner[0].x + corner[1].x)));
                center.y = 0.25f * (corner[3].y + (corner[2].y + (corner[0].y + corner[1].y)));
                cr = col.r;
                center.z = 0.25f * (corner[3].z + (corner[2].z + (corner[0].z + corner[1].z)));
                for (j = 0; j < 4; j++, pc++, pk++) {
                    fn_80313484(pc, &center, &dir);
                    fn_803134C4(&dir, &dir);
                    d = 1.0f - 0.5f * (1.0f + fn_8031354C(lit, &dir));
                    if (d < 0.0f) d = 0.0f;
                    if (d > 1.0f) d = 1.0f;
                    pk->r = (f32)cr * d;
                    pk->g = (f32)cg * d;
                    pk->b = (f32)cb * d;
                }
                u8 a3;
                a3 = RC.a;
                pos3(corner[0]);
                col4(cols[0].r, cols[0].g, cols[0].b, a3); tex2(0.0f, 0.0f);
                pos3(corner[1]); col4(cols[1].r, cols[1].g, cols[1].b, a3); tex2(1.0f, 0.0f);
                pos3(corner[2]); col4(cols[2].r, cols[2].g, cols[2].b, a3); tex2(1.0f, 1.0f);
                pos3(corner[3]); col4(cols[3].r, cols[3].g, cols[3].b, a3); tex2(0.0f, 1.0f);
            } else {
                u8 r;
                u8 g;
                u8 b;
                u8 a2;
                r = RC.r;
                g = RC.g;
                b = RC.b;
                a2 = RC.a;
                pos3(corner[0]);
                col4(r, g, b, a2); tex2(0.0f, 0.0f);
                pos3(corner[1]); col4(r, g, b, a2); tex2(1.0f, 0.0f);
                pos3(corner[2]); col4(r, g, b, a2); tex2(1.0f, 1.0f);
                pos3(corner[3]); col4(r, g, b, a2); tex2(0.0f, 1.0f);
            }
#if TARGET_PC
            fe10_effect_end();
#endif
        }
    }
}
}
