#include "game/names.h"
// WIP, does not match: hack version that does not compile to the right frame; the natural SetTint by-value form reaches the right registers but the wrong stack. See NOTES.
#include "game/rG_800A3D88/efflookup.h"

// Fade process on a battle character's tint (Col fields, step counter).
extern "C" {
f32 lerpPingPongFloat(f32, f32, int, int);
f32 easeOutCurve(f32, f32, f32, f32, int);
#if TARGET_PC
FE10_PROTO u32 colourRgbaLerp(fe10_rgba, fe10_rgba, f32);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80175E7C(a0, a1, a2) colourRgbaLerp(*(const fe10_rgba*)(a0), *(const fe10_rgba*)(a1), a2)  /* FE10_PROTO */
#else
u32 colourRgbaLerp(Col*, Col*, f32);
#endif
void gActorSetRgb(Mdl*, u8, u8, u8);
void gActorSetAlpha(Mdl*, u8);
void fxWeaponSetRgb(Eff*, Col*);
void nodeUnblock(void*);
#if TARGET_PC
struct TintP {
    u8 pad[0x30];
    FE10_P32(ChrE) chr;
    Col a;
    Col b;
    int mode;
    int total;
    int t;
};
#else
struct TintP {
    u8 pad[0x30];
    ChrE* chr;
    Col a;
    Col b;
    int mode;
    int total;
    int t;
};
#endif
static inline void ColSet(Col* c, u32 v) {
    c->r = v >> 24;
    c->g = v >> 16;
    c->b = v >> 8;
    c->a = v;
}
static inline void MdlTint(ChrE* c, Col* v) {
    gActorSetRgb(c->mdl, v->r, v->g, v->b);
    gActorSetAlpha(c->mdl, v->a);
}
void procBFadeActorUpdate(TintP* p) {
    Col t1; Col t2; Col tb; Col ta; Col col;
/*P*/
int j0; int k3;
int j1; Eff* y;
int j2; int k2;
Eff* x; int k1;
int j3; int k0;
ChrE* q1; ChrE* r3;
ChrE* q2; ChrE* r2;
ChrE* q3; ChrE* r1;
/*E*/
    f32 f;
    p->t++;
    switch (p->mode) {
    case 1:
        f = lerpPingPongFloat(0.0f, 1.0f, p->total, p->t);
        break;
    default:
        f = easeOutCurve(0.0f, 1.0f, p->total, p->t, 2);
        break;
    }
    tb = p->b;
    ta = p->a;
    u32 v = colourRgbaLerp(&ta, &tb, f);
    ColSet(&col, v);
    ChrE* c = p->chr;
    if (c->mdl != NULL) {
        t2 = col;
        MdlTint(c, &t2);
        ChrE* q;
        int i;
        for (q = c, i = 0; i < 2; i++, ADV(q)) {
            x = E4(c, i, q, j3, q3, j2, q2, j1, q1, j0, x);
            if (x != NULL) {
                y = E4(c, i, q, k3, r3, k2, r2, k1, r1, k0, y);
                t1 = col;
                fxWeaponSetRgb(y, &t1);
            }
        }
    }
    if (p->t >= p->total) nodeUnblock(p);
}
}
