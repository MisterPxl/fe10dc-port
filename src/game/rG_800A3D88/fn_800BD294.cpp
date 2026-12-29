#include "game/names.h"
#include "game/rG_800A3D88/chr.h"

// Battle character: step forward to melee range of the opponent.
extern "C" {
struct Arc { u8 p[4]; f32 m4, m8, mC, m10, m14; };
#if TARGET_PC
struct ChK { u8 p[0x30]; FE10_P32(Mdl) mdl; u8 p34[0x78 - 0x34]; FE10_P32(void) data; u8 p7c[4]; FE10_P32(ChK) m80; u8 p84[0x8C - 0x84]; FE10_P32(Arc) m8c; };
#else
struct ChK { u8 p[0x30]; Mdl* mdl; u8 p34[0x78 - 0x34]; void* data; u8 p7c[4]; ChK* m80; u8 p84[0x8C - 0x84]; Arc* m8c; };
#endif
struct W3 { u32 a, b, c; };
union VU { Vec v; W3 w; };
extern char lbl_803657E8[];
#define STR(n) (lbl_803657E8 + (n))
int gAnimChainNextEventTime(Mdl*, int, int);
s16 gActorEventSlotValue(Mdl*, int);
f32 battleSetupValue(const char*);
int gActorFindBoneByName(Mdl*, const char*);
int fxEntityJointPosition(ChK*, int, void*, int, int);
void fn_80313484(Vec*, Vec*, Vec*);
void fn_80313460(Vec*, Vec*, Vec*);
f32 fn_80313508(Vec*);
void fn_803134C4(Vec*, Vec*);
void fn_803134A8(Vec*, Vec*, f32);
f32 battleParamValue(void*, const char*);
static inline int Node(ChK* c, const char* const& n) {
    int k;
    if (c->mdl == NULL) k = -1;
    else { int t = gActorFindBoneByName(c->mdl, n); k = t; }
    return k;
}
static inline void Radius(ChK* c, Vec* a, Vec* b, int fr, f32& v) {
    if (c->mdl == NULL) { v = 4.0f; return; }
    v = 0.0f;
    if (fxEntityJointPosition(c, Node(c, STR(0xC2)), a, fr, 1)) {
        if (fxEntityJointPosition(c, Node(c, STR(0x26)), b, fr, 1)) {
            fn_80313484(a, b, a);
            v = fn_80313508(a);
        }
    }
    if (v < 0.001f) v = battleParamValue(c->data, STR(0x18E));
}
static inline f32 Abs(f32 v) { return __fabs(v); }
int fxEntityReachApproach(ChK* c) {
    Vec old;
    Vec va4;
    Vec vb;
    Vec a2, b2, a1, b1;
    Vec v68;
    VU r5c;
    Vec v50;
    VU r44;
    Vec v38, d2c, pos;
    VU r14;
    Vec v20;
    VU q14;
    Vec v8;
    f32 rb, ra, h, dist;
    Mdl* m = c->mdl;
    if (m == NULL) return 0;
    int fr = (int)m->frame;
    int to = gAnimChainNextEventTime(m, fr, 0xD);
    int d = to - fr;
    if (to < 0) return 0;
    int ev = c->mdl == NULL ? -1 : gActorEventSlotValue(c->mdl, 0xC);
    dist = (f32)ev;
    if (0.0f == dist) dist = battleSetupValue(STR(0x32E));
    r44.w.a = 0;
    r44.w.b = 0;
    r44.w.c = 0;
    fxEntityJointPosition(c, Node(c, STR(0x26)), &r44, -1, 0);
    *(W3*)&v50 = r44.w;
    v50.y = 0.0f;
    v50.z = 0.0f;
    *(W3*)&pos = *(W3*)&v50;
    ChK* o = c->m80;
    if (o != NULL) {
        r5c.w.a = 0;
        r5c.w.b = 0;
        r5c.w.c = 0;
        fxEntityJointPosition(o, Node(o, STR(0x26)), &r5c, -1, 0);
        *(W3*)&v68 = r5c.w;
        v68.y = 0.0f;
        v68.z = 0.0f;
        *(W3*)&v38 = *(W3*)&v68;
        fn_80313484(&v38, &pos, &d2c);
        Radius(c, &a1, &b1, to, ra);
        Radius(c->m80, &a2, &b2, -1, rb);
        if (dist < ra + rb) dist = ra + rb;
        if (fn_80313508(&d2c) > 0.0f) {
            fn_803134C4(&d2c, &d2c);
            fn_803134A8(&d2c, &d2c, dist);
            fn_80313484(&v38, &d2c, &pos);
        }
    }
    *(W3*)&old = *(W3*)&pos;
    r14.w.a = 0;
    r14.w.b = 0;
    r14.w.c = 0;
    fxEntityJointPosition(c, Node(c, STR(0x26)), &r14, to, 0);
    *(W3*)&v20 = r14.w;
    v20.y = 0.0f;
    v20.z = 0.0f;
    *(W3*)&va4 = *(W3*)&v20;
    h = old.x - va4.x;
    if (0.0f != h) {
        q14.w.a = 0;
        q14.w.b = 0;
        q14.w.c = 0;
        fxEntityJointPosition(c, Node(c, STR(0x26)), &q14, -1, 0);
        *(W3*)&v8 = q14.w;
        v8.y = 0.0f;
        v8.z = 0.0f;
        *(W3*)&vb = *(W3*)&v8;
        double p1 = __fabs(old.x - vb.x);
        double p2 = __fabs(va4.x - vb.x);
        f32 q2 = p2;
        if ((f32)p1 > q2) {
            Arc* a = c->m8c;
            a->m8 = 0.0f;
            a->mC = 0.0f;
            a->m10 = 0.0f;
            a->m4 = h;
            a->m14 = d;
        }
    }
    return 1;
}
}
