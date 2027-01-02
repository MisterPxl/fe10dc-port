#include "game/names.h"
#if TARGET_PC
#include "fe10/panel_replay.h"
#endif
#include "game/rG_800A3D88/types.h"

// Face portrait frame: draws the texture as six slices with optional fading edges and a scissor for wide screens.
extern "C" {
struct GXC { u8 r, g, b, a; };
struct Dim { u16 m0, m2; };
#if TARGET_PC
struct Face { u8 p[0x30]; FE10_P32(void) m30; u8 p34[0xC]; u8 m40, m41; u8 p42[6]; u32 m48; };
#else
struct Face { u8 p[0x30]; void* m30; u8 p34[0xC]; u8 m40, m41; u8 p42[6]; u32 m48; };
#endif
Dim** tplGetEntry(void*, int);
void gfxStateBegin();
void gfxStateEnd();
void transformSetTranslateScale(f32, f32, f32, f32);
#if TARGET_PC
FE10_PROTO void renderTextureLoadFromTable(void*, p32arg, int, int);
#else
void renderTextureLoadFromTable(void*, int, int, int);
#endif
int widescreenFlagGet();
#if TARGET_PC
FE10_PROTO void gfxSetStateCallback(ptr32<const void>, u32);
#else
void gfxSetStateCallback(void*, u32);
#endif
void scissorFromPackedRange(void*, u32);
void gfxDrawBegin(int);
void gfxSetQuadCorner0(f32, f32, f32, f32);
void gfxSetQuadCorner2(f32, f32, f32, f32);
void gfxSetQuadCorner3(f32, f32, f32, f32);
void gfxSetQuadCorner1(f32, f32, f32, f32);
#if TARGET_PC
FE10_PROTO void gfxSetVertexColours(fe10_rgba, fe10_rgba, fe10_rgba, fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80080940(a0, a1, a2, a3) gfxSetVertexColours(*(const fe10_rgba*)(a0), *(const fe10_rgba*)(a1), *(const fe10_rgba*)(a2), *(const fe10_rgba*)(a3))  /* FE10_PROTO */
#else
void gfxSetVertexColours(GXC*, GXC*, GXC*, GXC*);
#endif
void gfxDrawEnd();
void gfxClearStateCallback();
static inline Dim** Tex(Face* f) {
    if (f->m48 & 0x1000) return tplGetEntry(f->m30, 1);
    return tplGetEntry(f->m30, 0);
}
static inline void Col(GXC a, GXC b, GXC c, GXC d) { gfxSetVertexColours(&a, &b, &c, &d); }
void faceImageDraw(Face* f, int x, int y, int a, int flag, f32 z) {
/*P*/
const GXC* qd;
u8 g;
int x0;
int y0;
int tw;
const GXC* qb;
const GXC* qa;
f32 py0;
f32 u0;
f32 px0;
f32 px1;
f32 px2;
f32 px3;
f32 py1;
f32 py2;
f32 u1;
f32 u2;
f32 u3;
f32 v0;
f32 v1;
f32 v2;
int ca;
int cb;
int zero;
const GXC* pd;
const GXC* pb;
const GXC* pc;
int th;
const GXC* qc;
/*E*/
    g = f->m41;
    if (x < 0 || x > 0x260) return;
    if (f->m30 == NULL) return;
    Dim* t = *Tex(f);
    tw = t->m2;
    th = t->m0;
    x0 = x - (tw >> 1);
    y0 = y - th;
#if TARGET_PC
    fe10_portrait_begin(f, f->m30, x, y, a, g);
#endif
    gfxStateBegin();
    if (flag != 0) transformSetTranslateScale(0.0f, 0.0f, 96.0f + z, 1.0f);
    if ((f->m48 & 0x1000) == 0) renderTextureLoadFromTable(f->m30, 0, f->m40, 0x11);
    else renderTextureLoadFromTable(f->m30, 1, f->m40, 0x11);
    if (f->m48 & 0x8000) {
        ca = 0x4C;
        cb = 0x58;
        if (widescreenFlagGet()) {
            ca = (int)(608.0f * ca / 796.0f);
            cb = (int)(608.0f * cb / 796.0f);
        }
        int l = x - ca;
        if (f->m48 & 1) l = x - cb;
        int w = ca + cb;
        if (l < 0) w = (int)((u8*)cb + (l + ca));
        if (l < 0) l = 0;
        gfxSetStateCallback((void*)scissorFromPackedRange, (l << 16) | w);
    }
    gfxStateEnd();
    GXC k;
    GXC n;
    zero = 0;
    *(u32*)&n = zero;
    px0 = FACE_POS(x0);
    px1 = 32.0f + px0;
    px2 = px1 + (f32)(tw - 0x40);
    px3 = 32.0f + px2;
    py0 = FACE_POS(y0);
    py1 = py0 + (f32)(th - 0x10);
    py2 = 16.0f + py1;
    u0 = zero;
    u1 = 32.0f + u0;
    u2 = u1 + (f32)(tw - 0x40);
    u3 = 32.0f + u2;
    v0 = zero;
    v1 = v0 + (f32)(th - 0x10);
    v2 = 16.0f + v1;
    k.r = g;
    k.g = g;
    k.b = g;
    k.a = a;
    n.r = g;
    n.g = g;
    n.b = g;
    if (f->m48 & 1) {
        f32 t1;
        f32 t0;
        t0 = u0;
        t1 = u1;
        u0 = u3;
        u1 = u2;
        u3 = t0;
        u2 = t1;
    }
    gfxDrawBegin(3);
    gfxSetQuadCorner0(px0, py0, u0, v0);
    gfxSetQuadCorner2(px1, py0, u1, v0);
    gfxSetQuadCorner3(px0, py1, u0, v1);
    gfxSetQuadCorner1(px1, py1, u1, v1);
    if (f->m48 & 0x4000) Col(n, k, n, k);
    else Col(k, k, k, k);
    gfxDrawEnd();
    gfxDrawBegin(3);
    gfxSetQuadCorner0(px1, py0, u1, v0);
    gfxSetQuadCorner2(px2, py0, u2, v0);
    gfxSetQuadCorner3(px1, py1, u1, v1);
    gfxSetQuadCorner1(px2, py1, u2, v1);
    Col(k, k, k, k);
    gfxDrawEnd();
    gfxDrawBegin(3);
    gfxSetQuadCorner0(px2, py0, u2, v0);
    gfxSetQuadCorner2(px3, py0, u3, v0);
    gfxSetQuadCorner3(px2, py1, u2, v1);
    gfxSetQuadCorner1(px3, py1, u3, v1);
    if (f->m48 & 0x4000) Col(k, n, k, n);
    else Col(k, k, k, k);
    gfxDrawEnd();
    gfxDrawBegin(3);
    gfxSetQuadCorner0(px0, py1, u0, v1);
    gfxSetQuadCorner2(px1, py1, u1, v1);
    gfxSetQuadCorner3(px0, py2, u0, v2);
    gfxSetQuadCorner1(px1, py2, u1, v2);
    {
        pd = &k;
        pc = &k;
        pb = &k;
#if TARGET_PC
        const GXC* px = &k;   /* host: the Wii code keeps this pointer in the int parameter x */
        if (f->m48 & 0x4000) { pc = &n; px = pc; }
        if (f->m48 & 0x2000) pc = pd = &n;
        Col(*px, *pb, *pc, *pd);
#else
        x = (int)&k;
        if (f->m48 & 0x4000) { pc = &n; x = (int)pc; }
        if (f->m48 & 0x2000) pc = pd = &n;
        Col(*(const GXC*)x, *pb, *pc, *pd);
#endif
    }
    gfxDrawEnd();
    gfxDrawBegin(3);
    gfxSetQuadCorner0(px1, py1, u1, v1);
    gfxSetQuadCorner2(px2, py1, u2, v1);
    gfxSetQuadCorner3(px1, py2, u1, v2);
    gfxSetQuadCorner1(px2, py2, u2, v2);
    if (f->m48 & 0x2000) Col(k, k, n, n);
    else Col(k, k, k, k);
    gfxDrawEnd();
    gfxDrawBegin(3);
    gfxSetQuadCorner3(px2, py1, u2, v1);
    gfxSetQuadCorner0(px3, py1, u3, v1);
    gfxSetQuadCorner1(px2, py2, u2, v2);
    gfxSetQuadCorner2(px3, py2, u3, v2);
    {
        qd = &k;
        qc = qd;
        qb = qd;
        qa = qd;
        if (f->m48 & 0x4000) { qb = &n; qa = qb; }
        if (f->m48 & 0x2000) { qd = &n; qb = qd; }
        Col(*qa, *qb, *qc, *qd);
    }
    gfxDrawEnd();
    if (f->m48 & 0x8000) {
        gfxStateBegin();
        gfxClearStateCallback();
        gfxStateEnd();
    }
#if TARGET_PC
    fe10_menu_end();
#endif
}
}
