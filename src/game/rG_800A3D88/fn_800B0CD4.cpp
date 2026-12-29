#include "game/names.h"
#include "game/rG_800A3D88/chr.h"

// Battle character: turn the head bone towards the opponent's head.
extern "C" {
struct Mtx34 { f32 m[3][4]; };
struct Quat { f32 x, y, z, w; };
#if TARGET_PC
struct BoneH { u8 p[4]; FE10_P32(BoneH) m4; FE10_P32(BoneH) m8; u8 pc[0xEC - 0xC]; u32 ec; };
#else
struct BoneH { u8 p[4]; BoneH* m4; BoneH* m8; u8 pc[0xEC - 0xC]; u32 ec; };
#endif
#if TARGET_PC   /* FE10Battle.cms record: big-endian flags */
struct AnimH { u8 p[8]; FE10_BE16 m8; };
#else
struct AnimH { u8 p[8]; u16 m8; };
#endif
#if TARGET_PC
struct ChH { u8 p[0x30]; FE10_P32(Mdl) mdl; u8 p34[0x50 - 0x34]; u32 m50; u8 p54[0x68 - 0x54]; Quat m68; FE10_P32(void) data; FE10_P32(AnimH) m7c; FE10_P32(ChH) m80; };
#else
struct ChH { u8 p[0x30]; Mdl* mdl; u8 p34[0x50 - 0x34]; u32 m50; u8 p54[0x68 - 0x54]; Quat m68; void* data; AnimH* m7c; ChH* m80; };
#endif
struct W3 { u32 a, b, c; };
extern char lbl_803657E8[];
#define STR(n) (lbl_803657E8 + (n))
int gActorFindBoneByName(Mdl*, const char*);
int fxEntityJointPosition(ChH*, int, Vec*, int, int);
void* gActorOwnerSkeleton(Mdl*);
Mtx34* gActorInheritedPoseMatrices(Mdl*);
void* gActorInheritedBoneMatrices(Mdl*);
BoneH* gAnimSkeletonNodeAt(void*, int);
void fn_80312344(void*, void*);
void fn_80312494(Mtx34*, Mtx34*);
void fn_80312318(void*);
void fn_80312DB4(Mtx34*, Vec*, Vec*);
#if TARGET_PC
Vec gActorBoneWorldPosition(Mdl*, int);  /* by value on the host (tools/port/sretfix.py) */
#define fn_800076E8(o, ...) ((void)(*(o) = gActorBoneWorldPosition(__VA_ARGS__)))
#else
void gActorBoneWorldPosition(Vec*, Mdl*, int);
#endif
void fn_80313484(Vec*, Vec*, Vec*);
f32 fn_80313508(Vec*);
void fn_803134C4(Vec*, Vec*);
void fn_8031356C(Vec*, Vec*, Vec*);
void gAnimNodeAncestorRotationInverse(BoneH*, Mtx34*);
f32 fn_8031354C(Vec*, Vec*);
double fn_80295A90(double);
f32 battleParamValue(void*, const char*);
void fn_80312830(Mtx34*, Vec*, f32);
void fn_803135A8(Quat*, Mtx34*);
f32 battleSetupValue(const char*);
f32 animTimeScaleGet();
void fn_80313774(Quat*, Quat*, Quat*, f32);
void fn_803129AC(Mtx34*, Quat*);
void gAnimNodeWorldToLocalMatrices(BoneH*, Mtx34*);
void fn_80312378(Mtx34*, Mtx34*, Mtx34*);
void gAnimNodeWorldMatricesBuild(BoneH*, Mtx34*, void*);
#if TARGET_PC
FE10_PROTO ptr32<void> fxEntryHasNamedFlag(void*, const char*);
#else
void* fxEntryHasNamedFlag(void*, const char*);
#endif
static inline int Node(ChH* c, const char* const& n) {
    int k;
    if (c->mdl == NULL) k = -1;
    else { int t = gActorFindBoneByName(c->mdl, n); k = t; }
    return k;
}
int fxEntityHeadLookUpdate(ChH* c) {
    Mtx34 save, inv, rot, bm;
    Vec tgt, v60, v54, v48, v3c, v30;
    Quat q;
    Vec t0, t1;
/*P*/
int k2;
Mtx34* mats;
void* nodes;
int k;
BoneH* i;
ChH* o;
BoneH* b;
void* w;
/*E*/
    if (c->mdl == NULL) return 0;
    if (c->m7c == NULL) return 0;
    o = c->m80;
    if (o == NULL) return 0;
    if (o->m50 & 1) return 0;
    if (!(c->m50 & 0x40)) return 0;
    if (!fxEntityJointPosition(o, Node(o, STR(0x2B)), &tgt, -1, 0)) return 0;
    k = Node(c, STR(0x2B));
    k2 = Node(c, STR(0x30));
    if (k < 0 || k2 < 0) return 0;
    nodes = gActorOwnerSkeleton(c->mdl);
    mats = gActorInheritedPoseMatrices(c->mdl);
    w = gActorInheritedBoneMatrices(c->mdl);
    b = gAnimSkeletonNodeAt(nodes, k);
    fn_80312344((u8*)c->mdl + 0x10, &save);
    fn_80312494(&save, &inv);
    fn_80312318((u8*)c->mdl + 0x10);
    fn_80312DB4(&inv, &tgt, &tgt);
    fn_80312318(&rot);
    if (c->m7c->m8 & 0x80) {
        gActorBoneWorldPosition(&t0, c->mdl, k);
        v60 = t0;
        gActorBoneWorldPosition(&t1, c->mdl, k2);
        v54 = t1;
        fn_80313484(&v54, &v60, &v48);
        fn_80313484(&tgt, &v60, &v3c);
        v48.x = 0.0f;
        v3c.x = 0.0f;
        if (fn_80313508(&v48) > 0.0f && fn_80313508(&v3c)) {
            fn_803134C4(&v48, &v48);
            fn_803134C4(&v3c, &v3c);
            fn_8031356C(&v48, &v3c, &v30);
            if (fn_80313508(&v30) >= 0.001f) {
                gAnimNodeAncestorRotationInverse(b, &bm);
                fn_80312DB4(&bm, &v30, &v30);
                f32 dot = fn_8031354C(&v48, &v3c);
                if (dot >= 0.0f) {
                    f32 a = fn_80295A90(dot);
                    f32 lim = 0.017453292f * battleParamValue(c->data, STR(0x34));
                    if (a > lim) a = lim;
                    if (a < -lim) a = -lim;
                    fn_80312830(&rot, &v30, a);
                }
            }
        }
    }
    fn_803135A8(&q, &rot);
    f32 rate = battleSetupValue(STR(0x3D));
    f32 rt = rate * animTimeScaleGet();
    fn_80313774(&c->m68, &q, &c->m68, rt);
    fn_803129AC(&rot, &c->m68);
    gAnimNodeWorldToLocalMatrices(b, mats);
    fn_80312378(&mats[k], &rot, &mats[k]);
    gAnimNodeWorldMatricesBuild(b, mats, w);
    if (fxEntryHasNamedFlag(c->data, STR(0x46)) == NULL) {
        fn_80312494(&rot, &rot);
        for (i = b->m8; i != NULL; i = i->m4) {
            if ((i->ec >> 20) != (u32)k2) {
                gAnimNodeWorldToLocalMatrices(i, mats);
                fn_80312378(&mats[i->ec >> 20], &rot, &mats[i->ec >> 20]);
                gAnimNodeWorldMatricesBuild(i, mats, w);
            }
        }
    }
    fn_80312344(&save, (u8*)c->mdl + 0x10);
    return 1;
}
}
