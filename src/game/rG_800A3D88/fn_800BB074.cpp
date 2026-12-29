#include "game/names.h"
#include "game/rG_800A3D88/chr.h"

// Battle character: spawn a hit effect on the opponent.
extern "C" {
struct Mtx34 { f32 m[3][4]; };
#if TARGET_PC
struct ChH { u8 p[0x30]; FE10_P32(Mdl) mdl; u8 p34[0x58 - 0x34]; s16 m58, m5a; u8 p5c[0x78 - 0x5C]; FE10_P32(void) data; u8 p7c[4]; FE10_P32(ChH) m80; };
#else
struct ChH { u8 p[0x30]; Mdl* mdl; u8 p34[0x58 - 0x34]; s16 m58, m5a; u8 p5c[0x78 - 0x5C]; void* data; u8 p7c[4]; ChH* m80; };
#endif
#if TARGET_PC   /* FE10Battle.cms record: big-endian flags */
struct EfC { u8 p[8]; FE10_BE16 m8; };
#else
struct EfC { u8 p[8]; u16 m8; };
#endif
#if TARGET_PC
struct EfN { u8 p[0xE]; u8 mE; u8 pf[0xC4 - 0xF]; FE10_P32(EfC) mC4; };
#else
struct EfN { u8 p[0xE]; u8 mE; u8 pf[0xC4 - 0xF]; EfC* mC4; };
#endif
#if TARGET_PC
struct Ef { u8 p[0x30]; FE10_P32(EfN) m30; };
#else
struct Ef { u8 p[0x30]; EfN* m30; };
#endif
struct Sc { u8 m0, m1; s16 m2; };
struct W3 { u32 a, b, c; };
union VU { Vec v; W3 w; };
extern char lbl_803657E8[];
#define STR(n) (lbl_803657E8 + (n))
void* effectNamePick(ChH*, Sc*);
Ef* effectNodeCreateByName(void*, ChH*);
int gActorFindBoneByName(Mdl*, const char*);
int fxEntityJointPosition(ChH*, int, void*, int, int);
f32 battleParamValue(void*, const char*);
f32 fixedS16ToFloat(int);
void fn_80312654(Mtx34*, int, f32);
void fn_80312DB4(Mtx34*, Vec*, Vec*);
void fn_80313460(Vec*, Vec*, Vec*);
void effectSetPositionFromVec(Ef*, Vec*);
void effectSetAngleYOrRandom(Ef*, f32);
static inline int Node(ChH* c, const char* const& n) {
    int k;
    if (c->mdl == NULL) k = -1;
    else { int t = gActorFindBoneByName(c->mdl, n); k = t; }
    return k;
}
int fxEntityEffectSpawnForEntry(ChH* c, Sc* s) {
    Mtx34 m1, m2;
    Vec out, sh, b2, b1;
    W3 arg;
    VU s1;
    Vec k1;
    VU r1, t, r2;
    Vec k2;
    VU s2;
    ChH* o;
    Ef* e;
    void* d = effectNamePick(c, s);
    if (d == NULL) return 0;
    e = effectNodeCreateByName(d, c);
    if (e != NULL) {
    o = c->m80;
    if (e->m30->mC4->m8 & 0x80) {
        r1.w.a = 0;
        r1.w.b = 0;
        r1.w.c = 0;
        fxEntityJointPosition(o, Node(o, STR(0x26)), &r1, -1, 0);
        s1.w = r1.w;
        k1.x = 0.0f;
        k1.y = battleParamValue(o->data, STR(0x16D));
        k1.z = battleParamValue(o->data, STR(0x176));
        fn_80312654(&m1, 0x79, 0.017453292f * fixedS16ToFloat(o->m58));
        fn_80312DB4(&m1, &k1, &k1);
        fn_80313460(&s1.v, &k1, &s1.v);
        t.w = s1.w;
        t.v.y = fixedS16ToFloat(o->m5a);
        *(W3*)&b2 = t.w;
        out = b2;
    } else {
        r2.w.a = 0;
        r2.w.b = 0;
        r2.w.c = 0;
        fxEntityJointPosition(o, Node(o, STR(0x26)), &r2, -1, 0);
        s2.w = r2.w;
        k2.x = 0.0f;
        k2.y = battleParamValue(o->data, STR(0x16D));
        k2.z = battleParamValue(o->data, STR(0x176));
        fn_80312654(&m2, 0x79, 0.017453292f * fixedS16ToFloat(o->m58));
        fn_80312DB4(&m2, &k2, &k2);
        fn_80313460(&s2.v, &k2, &s2.v);
        *(W3*)&b1 = s2.w;
        out = b1;
    }
    if (s != NULL && s->m2 == 0x70) {
        if (fxEntityJointPosition(o, Node(o, STR(0x304)), &sh, -1, 0)) out = sh;
    }
    arg = *(W3*)&out;
    effectSetPositionFromVec(e, (Vec*)&arg);
    effectSetAngleYOrRandom(e, fixedS16ToFloat(o->m58));
    e->m30->mE = 3;
    return 1;
    }
    return 0;
}
}
