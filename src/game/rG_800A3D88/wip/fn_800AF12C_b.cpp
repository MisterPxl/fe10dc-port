#include "game/names.h"
// WIP, does not match: 7/278 lines, right size. Only the three byte shifts after colourRgbaLerp: ours get r5/r4/r0, the original reuses r0 for each store. About 30 spellings of the byte stores did not move it. Replaces wip/fn_800AF12C.cpp.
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
static inline Col MkC(u32 v) { Col c; c.r = v >> 24; c.g = v >> 16; c.b = v >> 8; c.a = v; return c; }
static inline void ColR(Col& c, u32 v) { c.r = v >> 24; c.g = v >> 16; c.b = v >> 8; c.a = v; }
static inline void ColV(Col* c, const u32& v) { c->r = v >> 24; c->g = v >> 16; c->b = v >> 8; c->a = v; }
static inline void ColB(Col* c, u8 r, u8 g, u8 b, u8 a) { c->r = r; c->g = g; c->b = b; c->a = a; }
static inline u8 R0(u32 v) { return v >> 24; }
static inline u8 R1(u32 v) { return v >> 16; }
static inline u8 R2(u32 v) { return v >> 8; }
static inline u8 R3(u32 v) { return v; }
static inline u32 S0(u32 v) { return v >> 24; }
static inline u32 S1(u32 v) { return v >> 16; }
static inline u32 S2(u32 v) { return v >> 8; }
static inline void SetB(u8& d, u8 v) { d = v; }
static inline void SetI(u8* d, u32 v, int s) { *d = v >> s; }
void procBFadeActorUpdate(TintP* p) {
    Col t1; Col t2; Col tb; Col ta; Col col;
/*P*/
int i;
ChrE* c;
int j0;
int k3;
int j1;
Eff* y;
int j2;
ChrE* q;
int k2;
Eff* x;
int k1;
int j3;
int k0;
ChrE* q1;
ChrE* r3;
ChrE* q2;
ChrE* r2;
ChrE* q3;
ChrE* r1;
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
    c = p->chr;
    *(u32*)&t2 = *(u32*)&col;
    if (c->mdl != NULL) {
        MdlTint(c, &t2);
        for (q = c, i = 0; i < 2; i++, ADV(q)) {
            x = E4(c, i, q, j3, q3, j2, q2, j1, q1, j0, x);
            if (x != NULL) {
                y = E4(c, i, q, k3, r3, k2, r2, k1, r1, k0, y);
                *(u32*)&t1 = *(u32*)&col;
                fxWeaponSetRgb(y, &t1);
            }
        }
    }
    if (p->t >= p->total) nodeUnblock(p);
}
}
