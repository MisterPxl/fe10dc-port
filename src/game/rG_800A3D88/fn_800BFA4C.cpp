#include "game/names.h"
#if TARGET_PC
#include "fe10/actor_replay.h"
#endif
#include "game/rG_800A3D88/types.h"

// Attached effect: follow the bones of the model it is attached to, then apply scale and offset.
extern "C" {
typedef f32 Mt[3][4];
#if TARGET_PC
struct Bone { u8 p[4]; FE10_P32(Bone) m4; FE10_P32(Bone) m8; u8 pc[4]; Mt m10; u8 p40[0xEC - 0x40]; u32 ec; };
#else
struct Bone { u8 p[4]; Bone* m4; Bone* m8; u8 pc[4]; Mt m10; u8 p40[0xEC - 0x40]; u32 ec; };
#endif
#if TARGET_PC
struct EMdl { u8 p[0x10]; Mt m10; u8 p40[0x64 - 0x40]; FE10_P32(void) m64; u8 p68[0x84 - 0x68]; int m84; };
#else
struct EMdl { u8 p[0x10]; Mt m10; u8 p40[0x64 - 0x40]; void* m64; u8 p68[0x84 - 0x68]; int m84; };
#endif
#if TARGET_PC
struct EAtt { u8 p[0x30]; FE10_P32(EMdl) m30; u8 p34[0x5C - 0x34]; s16 m5c; };
#else
struct EAtt { u8 p[0x30]; EMdl* m30; u8 p34[0x5C - 0x34]; s16 m5c; };
#endif
/* FE10Battle.cms effect/weapon record (lbl_804CB674, 0x24 bytes): pointers relocated natively,
   numbers big-endian on the host (m22 = attach scale, 0x100 = 1.0) */
struct EDat { u8 p[0x22]; FE10_BE16 m22; };
#if TARGET_PC
struct Eff {
    u8 p[0x34];
    FE10_P32(EMdl) m34;
    FE10_P32(EDat) m38;
    FE10_P32(EAtt) m3c;
    u8 p40[4];
    s16 m44;
    u16 m46;
    f32 m48, m4c, m50, m54;
};
#else
struct Eff {
    u8 p[0x34];
    EMdl* m34;
    EDat* m38;
    EAtt* m3c;
    u8 p40[4];
    s16 m44;
    u16 m46;
    f32 m48, m4c, m50, m54;
};
#endif
extern char lbl_80365B64[];
f32 fixedS16ToFloat(int);
u8* gActorInheritedPoseMatrices(EMdl*);
u8* gActorInheritedBoneMatrices(EMdl*);
u8 fxKindForMode(EDat*, int);
int gActorBoneIndexByName(EMdl*, const char*);
Bone* gActorBoneAt(EMdl*, int);
void fn_80312344(const void*, void*);
void fn_80312378(const void*, const void*, void*);
void fxWeaponJointMatrixChain(Bone*, Bone*, u8*, u8*, u8*, int);
void gActorSkinVerticesCompute(EMdl*);
void gActorBoneSocketWorldPlace(EMdl*, int, Mt);
void gAnimNodeAncestorRotationInverse(Bone*, Mt);
void fn_8031292C(Mt, f32, f32, f32);
void fn_803128AC(Mt, f32, f32, f32);
void fn_80312654(Mt, int, f32);
#define MAT(base, b) ((base) + ((b)->ec >> 20) * 0x30)
static inline void Link(Eff* e, EMdl* src, u8* ms, u8* md, u8* mc, const char* n, Bone*& c) {
    Mt t1, t2;
int ib;
Bone* d;
Bone* bb;
Bone* ba;
int ia;
        ia = gActorBoneIndexByName(src, n);
        ib = gActorBoneIndexByName(e->m34, n);
        if (ia >= 0 && ib >= 0) {
            ba = gActorBoneAt(src, ia);
            bb = gActorBoneAt(e->m34, ib);
            fn_80312344(MAT(ms, ba), MAT(md, bb));
            fn_80312378(MAT(md, bb), bb->m10, MAT(mc, bb));
            c = bb->m8;
            if (c != NULL) {
                d = ba->m8;
                if (d != NULL) {
                    fn_80312344(MAT(ms, d), MAT(md, c));
                    fn_80312378(MAT(md, c), c->m10, MAT(mc, c));
                    if (c->m4 != NULL && d->m4 != NULL) fxWeaponJointMatrixChain(d->m4, c->m4, ms, md, mc, 2);
                    if (c->m8 != NULL) {
                        if (d->m8 != NULL) {
                            fxWeaponJointMatrixChain(d->m8, c->m8, ms, md, mc, 2);
                        } else {
                            fn_80312378(MAT(ms, d), c->m10, t2);
                            fn_80312378(t2, MAT(md, c->m8), MAT(md, c->m8));
                        }
                    }
                } else {
                    fn_80312378(MAT(ms, ba), bb->m10, t1);
                    fn_80312378(t1, MAT(md, bb->m8), MAT(md, bb->m8));
                }
            }
            gActorSkinVerticesCompute(e->m34);
        }
}
void fxWeaponPoseUpdate(Eff* e) {
    Mt m128, mf8, mc8, m98, m68;
EMdl* src;
Bone* c;
u8* ms;
u8* md;
u8* mc;
const char* n;
    if (e->m34 == NULL) return;
    EAtt* a = e->m3c;
    if (a == NULL) return;
    if (e->m44 < 0) return;
    src = a->m30;
    e->m34->m84 = (int)(256.0f * fixedS16ToFloat(a->m5c));
    if (e->m34->m64 != NULL) {
        ms = gActorInheritedPoseMatrices(src);
        md = gActorInheritedPoseMatrices(e->m34);
        mc = gActorInheritedBoneMatrices(e->m34);
        n = NULL;
        switch (fxKindForMode(e->m38, -1)) {
        case 0xA:
            n = lbl_80365B64 + 0x26;
            break;
        case 0xB:
            n = lbl_80365B64 + 0x2C;
            break;
        }
        Link(e, src, ms, md, mc, n, c);
        fn_80312344(src->m10, e->m34->m10);
    } else {
        if (e->m46 & 2) return;
        Bone* b = gActorBoneAt(src, e->m44);
        gActorBoneSocketWorldPlace(src, e->m44, mf8);
#if TARGET_PC
        fe10_battle_socket(e->m34, src, e->m44);
#endif
        gAnimNodeAncestorRotationInverse(b, m128);
        fn_80312378(mf8, m128, e->m34->m10);
    }
    f32 sc = e->m54;
    f32 s = sc * (0.00390625f * e->m38->m22);
    if (1.0f != s) {
        fn_8031292C(mc8, s, s, s);
        fn_80312378(e->m34->m10, mc8, e->m34->m10);
    }
    fn_803128AC(m98, e->m48, e->m4c, e->m50);
    fn_80312378(e->m34->m10, m98, e->m34->m10);
    if (e->m46 & 0x20) {
        fn_80312654(m68, 0x79, 3.1415927f);
        fn_80312378(e->m34->m10, m68, e->m34->m10);
    }
}
}
