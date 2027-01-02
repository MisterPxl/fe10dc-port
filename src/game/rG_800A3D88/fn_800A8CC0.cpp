#include "game/names.h"
#include "game/rG_800A3D88/chr.h"

#if TARGET_PC
#include "fe10/panel_replay.h"
#endif

// Lens flare: projects the sun to the screen, fades on the Z peek, draws one sprite per element along the screen centre line.
extern "C" {
struct FlTex { u8 p[4]; u16 m4; u8 p6[0x10 - 6]; f32 m10; f32 m14; };
#if TARGET_PC
struct FlDat { u8 p[8]; u8 c0, c1, c2, c3; u8 pC[0x14 - 0xC]; FE10_P32(FlTex) tex; };
#else
struct FlDat { u8 p[8]; u8 c0, c1, c2, c3; u8 pC[0x14 - 0xC]; FlTex* tex; };
#endif
#if TARGET_PC
struct FlEl { u8 p[4]; FE10_P32(FlDat) d; f32 m8; };
#else
struct FlEl { u8 p[4]; FlDat* d; f32 m8; };
#endif
#if TARGET_PC
struct Fl { u8 p[0x30]; u8 m30; u8 p31[3]; Vec m34; FE10_P32(void) m40; int m44; FE10_P32(FlEl) m48; u8 m4c; };
#else
struct Fl { u8 p[0x30]; u8 m30; u8 p31[3]; Vec m34; void* m40; int m44; FlEl* m48; u8 m4c; };
#endif
void* gActorOwnerTexturePack(void*);
#if TARGET_PC
FE10_PROTO void gCameraTransformPoint(p32arg, Vec*, Vec*);
#else
void gCameraTransformPoint(int, Vec*, Vec*);
#endif
f32 fn_80313508(Vec*);
f32 lerpFloat(f32, f32, f32, f32);
void fn_803134C4(Vec*, Vec*);
f32 fn_8031354C(Vec*, Vec*);
#if TARGET_PC   /* float width of the definition: PowerPC registers hold both, host registers do not */
double fn_80295A90(double);
#else
double fn_80295A90(f32);
#endif
void fn_80303E8C(u16, u16, u32*);
#if TARGET_PC
u32 fe10_peek_z(u16 x, u16 y);   /* port/rvl-extra/gx_aurora.cpp */
#endif
void gfxStateBegin();
void gfxStateEnd();
void transformSetTranslateScale(f32, f32, f32, f32);
#if TARGET_PC
FE10_PROTO void gfxStateLoadSheetTexture(void*, p32arg, int);
#else
void gfxStateLoadSheetTexture(void*, u16, int);
#endif
void gfxSetAlphaScale(u8);
void gfxResetState();
void gfxDrawBegin(int);
void gfxSetQuadCorner0(f32, f32, f32, f32);
void gfxSetQuadCorner1(f32, f32, f32, f32);
void drawStateQuadFinish(int);
void gfxRotateQuadAbout(f32, f32, f32);
void gfxSetColour(u8, u8, u8, u8);
void gfxDrawEnd();
#if TARGET_PC   /* rounding can give a little more than 1: acos is nan then, and with it the angle of the lens flare */
static inline f32 Ac(f32 x) { return fn_80295A90(x > 1.0f ? 1.0f : x < -1.0f ? -1.0f : x); }
#else
static inline f32 Ac(f32 x) { return fn_80295A90(x); }
#endif
void lensFlareDraw(Fl* p) {
int a;
int o;
f32 hw;
f32 hh;
f32 ang;
int n;
int i;
void* res;
FlEl* e;
FlDat* d;
FlTex* x;
u16 id;
f32 a0;
f32 u;
f32 v;
f32 sx;
f32 sy;
f32 sz;
f32 b0;
f32 b1;
u8 c0;
u8 c1;
u8 c2;
u8 c3;
    Vec s;
    if (p->m30 != 0 && p->m40 != NULL && p->m44 != 0) {
    a = 0;
    res = gActorOwnerTexturePack(p->m40);
    hw = 304.0f;
    hh = 224.0f;
    gCameraTransformPoint(0, &p->m34, &s);
    if (s.z < 0.0f) {
        s.z = 0.0f;
        f32 dd = fn_80313508(&s);
        if (dd < 1.0f) {
            a = (int)lerpFloat(255.0f, 0.0f, 1.0f, dd);
        }
    }
    if (a == 0) {
        p->m4c = 0;
    } else {
    Vec t = s;
    ang = 0.0f;
    t.z = 0.0f;
    if (fn_80313508(&t) > 0.0f) {
        Vec up = {0.0f, 1.0f, 0.0f};
        fn_803134C4(&t, &t);
        f32 c = Ac(fn_8031354C(&up, &t));
        if (t.x < 0.0f) c *= -1.0f;
        ang = 57.29578f * c;
    }
    u32 z;
#if TARGET_PC
    z = fe10_peek_z(s.x * hw + hw, hh - s.y * hh);
#else
    fn_80303E8C(s.x * hw + hw, hh - s.y * hh, &z);
#endif
    if (z <= 0xFFC000) {
        if (p->m4c != 0) p->m4c--;
    } else {
        if (p->m4c < 8) p->m4c++;
    }
    n = a * p->m4c / 8;
    if (n != 0) {
    for (i = 0, o = 0; i < p->m44; o += 0xC, i++) {
        e = (FlEl*)((u8*)p->m48 + o);
        d = e->d;
        x = d->tex;
        if (x != NULL) {
            id = x->m4;
            sz = e->m8;
            u = lerpFloat(s.x, 0.0f, p->m44 / 2.0f, i);
            v = lerpFloat(s.y, 0.0f, p->m44 / 2.0f, i);
            sx = 1.25f * (u * hw) + hw;
            sy = hh - 1.25f * (v * hh);
#if TARGET_PC
            fe10_menu_begin(p, e, FE10_LENS_FLARE);
#endif
            gfxStateBegin();
            transformSetTranslateScale(sx, sy, 800.0f, sz);
            gfxStateLoadSheetTexture(res, id, 0x20);
            gfxSetAlphaScale(n);
            gfxStateEnd();
            f32 u0 = 0.0f; a0 = 1.0f; b0 = u0; b1 = a0;
            if (a0 != x->m10) a0 = x->m10;
            if (1.0f != x->m14) { b0 = 1.0f; b1 = 1.0f - x->m14; }
            c0 = d->c0; c1 = d->c1; c2 = d->c2; c3 = d->c3;
            gfxDrawBegin(2);
            gfxSetQuadCorner0(-64.0f, -64.0f, u0, b0);
            gfxSetQuadCorner1(64.0f, 64.0f, a0, b1);
            drawStateQuadFinish(0);
            gfxRotateQuadAbout(0.0f, 0.0f, ang);
            gfxSetColour(c0, c1, c2, c3);
            gfxDrawEnd();
#if TARGET_PC
            fe10_menu_end();
#endif
        }
    }
    gfxResetState();
    }
    }
    }
}
}
