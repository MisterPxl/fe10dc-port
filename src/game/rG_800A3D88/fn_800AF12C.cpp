#include "game/names.h"
#include "game/rG_800A3D88/efflookup.h"

// Fade process on a battle character's tint (colour blend, step counter).
// The blend returns a 4-byte colour struct by value (stored byte-wise with r0);
// returning u32 and splitting it by hand gives the wrong registers.
// Local order from a hill climb; the effect lookup is the hand-unfolded E4 (see NOTES.md).
extern "C" {
struct Rgba { u8 r, g, b, a; };
f32 lerpPingPongFloat(f32, f32, int, int);
f32 easeOutCurve(f32, f32, f32, f32, int);
Rgba colourRgbaLerp(Rgba*, Rgba*, f32);
void gActorSetRgb(Mdl*, u8, u8, u8);
void gActorSetAlpha(Mdl*, u8);
void fxWeaponSetRgb(Eff*, Col*);
void nodeUnblock(void*);
struct TintP {
    u8 pad[0x30];
    ChrE* chr;
    Rgba a;
    Rgba b;
    int mode;
    int total;
    int t;
};
static inline void MdlTint(ChrE* c, Col* v) {
    gActorSetRgb(c->mdl, v->r, v->g, v->b);
    gActorSetAlpha(c->mdl, v->a);
}
void procBFadeActorUpdate(TintP* p) {
    Col t1; Col t2; Rgba tb; Rgba ta;
    int i;
    int j0;
    int j1;
    Eff* y;
    int j2;
    int k2;
    int k3;
    Eff* x;
    ChrE* c;
    int k1;
    int j3;
    int k0;
    ChrE* q1;
    ChrE* r3;
    ChrE* q;
    ChrE* q2;
    ChrE* r2;
    ChrE* q3;
    ChrE* r1;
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
    Rgba col = colourRgbaLerp(&ta, &tb, f);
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
