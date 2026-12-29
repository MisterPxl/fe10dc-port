#include "game/names.h"
#include "game/rG_800A3D88/types.h"

// Character effect hook: aim the effect at its bone, stretch it to the opponent, hand over on hit.
extern "C" {
struct Vec { f32 x, y, z; };
struct W3 { u32 a, b, c; };
struct Mdl { u32 flags; };
struct Bone { u8 p[0x60]; f32 m60; };
#if TARGET_PC
struct ChrU { u8 p[0x30]; FE10_P32(Mdl) mdl; u8 p34[0x58 - 0x34]; s16 m58, m5a; u8 p5c[0x78 - 0x5C]; FE10_P32(void) data; u8 p7c[4]; FE10_P32(void) m80; };
#else
struct ChrU { u8 p[0x30]; Mdl* mdl; u8 p34[0x58 - 0x34]; s16 m58, m5a; u8 p5c[0x78 - 0x5C]; void* data; u8 p7c[4]; void* m80; };
#endif
struct Ev { u8 p[2]; s16 m2; };
#if TARGET_PC
struct Ctx {
    FE10_P32(Mdl) m0;
    u16 m4;
    u8 p6[8];
    u8 me;
    u8 pf[0x28 - 0xF];
    Vec m28;
    Vec m34;
    u8 p40[0x54 - 0x40];
    f32 m54;
    u8 p58[0xA4 - 0x58];
    FE10_P32(ChrU) mA4;
    int mA8;
    int mAC;
    FE10_P32(Ev) mB0;
    u8 pb4[0xC4 - 0xB4];
    FE10_P32(void) mC4;
};
#else
struct Ctx {
    Mdl* m0;
    u16 m4;
    u8 p6[8];
    u8 me;
    u8 pf[0x28 - 0xF];
    Vec m28;
    Vec m34;
    u8 p40[0x54 - 0x40];
    f32 m54;
    u8 p58[0xA4 - 0x58];
    ChrU* mA4;
    int mA8;
    int mAC;
    Ev* mB0;
    u8 pb4[0xC4 - 0xB4];
    void* mC4;
};
#endif
#if TARGET_PC
struct Pr { u8 p[0x30]; FE10_P32(Ctx) m30; };
#else
struct Pr { u8 p[0x30]; Ctx* m30; };
#endif
extern char lbl_803657E8[];
#define STR(n) (lbl_803657E8 + (n))
int fxEntityJointPosition(ChrU*, int, Vec*, int, int);
void effectSetPositionFromVec(Pr*, Vec*);
void fn_803134C4(Vec*, Vec*);
f32 vectorAngleBetween(const Vec*, Vec*);
void effectSetAngleXOrRandom(Pr*, f32);
void fn_80313484(Vec*, Vec*, Vec*);
f32 fn_80313508(Vec*);
int gActorFindBoneByName(Mdl*, const char*);
Bone* gActorBoneAt(Mdl*, int);
void effectSetAngleYOrRandom(Pr*, f32);
int effectNodeChainMatchesId(Pr*, int);
int battleEventHasCode67WithRecord(Ev*);
void* effectRecordForEntry(void*);
Pr* effectNodeCreateByName(void*, Pr*);
f32 fixedS16ToFloat(int);
void* procBCamActorFind();
void fxSeqOwnerPop(void*);
void fxSeqUpdateMotion(void*, int);
void effectFadeOutStart(Pr*, int);
#if TARGET_PC
Vec effectQuakeBoneOffset(Pr*);  /* by value on the host (tools/port/sretfix.py) */
#define fn_800E240C(o, ...) ((void)(*(o) = effectQuakeBoneOffset(__VA_ARGS__)))
#else
void effectQuakeBoneOffset(Vec*, Pr*);
#endif
void bcamSetExtraOffset(void*, Vec*);
static inline int Node(ChrU* c, const char* const& n) {
    int k;
    if (c->mdl == NULL) k = -1;
    else { int t = gActorFindBoneByName(c->mdl, n); k = t; }
    return k;
}
static inline void Stretch(Pr* p, Mdl* m, f32 d) {
    int k = gActorFindBoneByName(m, STR(0x30B));
    if (d > 0.0f && k >= 0) {
        Bone* b = gActorBoneAt(m, k);
        if (b->m60 > 0.0f) p->m30->m54 = d / b->m60;
    }
}
static inline void Send(Pr* p, const Vec& v) {
    Vec a;
    *(W3*)&a = *(W3*)&v;
    effectSetPositionFromVec(p, &a);
}
static inline void Cur(W3* out, Pr* p) {
    Vec r;
    effectQuakeBoneOffset(&r, p);
    *out = *(W3*)&r;
}
static inline void Send3(void* b, const Vec& v) {
    Vec a;
    *(W3*)&a = *(W3*)&v;
    bcamSetExtraOffset(b, &a);
}
static inline void Hand2(Pr* o, ChrU* c, Vec* a) {
    Vec v8, r;
    *(u32*)&r.x = 0;
    *(u32*)&r.y = 0;
    *(u32*)&r.z = 0;
    fxEntityJointPosition(c, Node(c, STR(0x26)), &r, -1, 0);
    *(W3*)&v8 = *(W3*)&r;
    v8.y = fixedS16ToFloat(c->m5a);
    f32 f = fixedS16ToFloat(c->m58);
    *(W3*)a = *(W3*)&v8;
    effectSetPositionFromVec(o, a);
    effectSetAngleYOrRandom(o, f);
}
static inline void Hand(Pr* o, ChrU* c) {
    Vec a;
    Hand2(o, c, &a);
}
void effectAttachedUpdate(Pr* p) {
    Ctx* x = p->m30;
    Mdl* m;
    ChrU* c;
    int kind;
    Ev* ev;
    Vec h;
    c = x->mA4;
    m = x->m0;
    int nd = x->mA8;
    kind = x->mAC;
    ev = x->mB0;
    if (c->data != NULL) {
    switch (kind) {
    case 9:
    case 13:
        if (fxEntityJointPosition(c, nd, &h, -1, 0)) {
            Send(p, h);
            if (c->m80 != NULL) {
                Vec q = p->m30->m34;
                Vec kv = {1.0f, 0.0f, 0.0f};
                Vec dir;
                *(u32*)&dir.x = 0;
                *(u32*)&dir.y = 0;
                *(u32*)&dir.z = 0;
                dir.x = q.x - h.x;
                dir.y = q.y - h.y;
                fn_803134C4(&dir, &dir);
                if (dir.x < 0.0f) dir.x *= -1.0f;
                effectSetAngleXOrRandom(p, 57.29578f * vectorAngleBetween(&kv, &dir));
                fn_80313484(&q, &h, &h);
                Stretch(p, m, fn_80313508(&h));
            }
        }
        if (kind == 13) {
            Vec v98, v8c;
            if (fxEntityJointPosition(c, Node(c, STR(0x2B)), &v98, -1, 0)) {
                if (fxEntityJointPosition(c, Node(c, STR(0x30)), &v8c, -1, 0)) {
                    fn_80313484(&v8c, &v98, &h);
                    Vec kz = {0.0f, 0.0f, 1.0f};
                    Vec d;
                    *(u32*)&d.x = 0;
                    *(u32*)&d.y = 0;
                    *(u32*)&d.z = 0;
                    d.x = h.x;
                    d.z = h.z;
                    fn_803134C4(&d, &d);
                    f32 r = 57.29578f * vectorAngleBetween(&kz, &d);
                    if (d.x < 0.0f) r *= -1.0f;
                    effectSetAngleYOrRandom(p, r);
                }
            }
        }
        break;
    case 8: {
        Vec a = x->m28;
        Vec b = p->m30->m34;
        fn_80313484(&b, &a, &h);
        Stretch(p, m, fn_80313508(&h));
        break;
    }
    }
    if (ev != NULL) {
        switch (ev->m2) {
        case 0x6E:
        case 0x6F:
            if (effectNodeChainMatchesId(p, 5)) {
                Pr* o;
                if (battleEventHasCode67WithRecord(ev)) {
                    void* s = effectRecordForEntry(p->m30->mC4);
                    if (s != NULL) {
                        o = effectNodeCreateByName(s, p);
                        if (o != NULL) {
                            Hand(o, c);
                            o->m30->me = 3;
                            o->m30->m4 = p->m30->m4;
                            p->m30->m4 = 0;
                            void* bd = procBCamActorFind();
                            if (bd != NULL) {
                                fxSeqOwnerPop(bd);
                                fxSeqUpdateMotion(bd, 0);
                            }
                            break;
                        }
                    }
                }
                p->m30->m4 = 2;
                if (c->mdl != NULL) c->mdl->flags &= ~8;
            }
            break;
        case 0x70:
            if (effectNodeChainMatchesId(p, 1)) effectFadeOutStart(p, -1);
            break;
        }
    }
    }
    Vec t;
    Cur((W3*)&t, p);
    if (fn_80313508(&t) > 0.0f) {
        void* bd = procBCamActorFind();
        if (bd != NULL) Send3(bd, t);
    }
}
}
