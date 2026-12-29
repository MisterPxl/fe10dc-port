#include "game/names.h"
#include "game/rG_800A3D88/chr.h"

// Battle character: world position of a model node, optionally at a given frame.
extern "C" {
struct Mtx34 { f32 m[3][4]; };
#if TARGET_PC
struct ChP { u8 p[0x30]; FE10_P32(Mdl) mdl; };
#else
struct ChP { u8 p[0x30]; Mdl* mdl; };
#endif
struct Anim { u8 p[0x18]; int m18; };
void fn_80312344(void*, void*);
void fn_80312318(void*);
Anim* gActorOwnerClip(Mdl*);
Vec gActorBoneWorldPosition(Mdl*, int);
void* gActorBoneAt(Mdl*, int);
void gActorBonesSetFlags(Mdl*, int);
void gAnimNodeAncestorsClearFlags(void*, int);
void gActorPoseUpdateNoSkin(Mdl*);
void gActorBonesClearFlagsFromChain(Mdl*, int);
int fxEntityJointPosition(ChP* c, int k, Vec* out, int fr, int raw) {
    Mtx34 save;
    if (k < 0) return 0;
    if (raw) {
        fn_80312344((u8*)c->mdl + 0x10, &save);
        fn_80312318((u8*)c->mdl + 0x10);
    }
    Anim* a = gActorOwnerClip(c->mdl);
    if (a != NULL) {
        if (fr > a->m18) fr = a->m18;
        if (c->mdl->frame == (f32)fr) fr = -1;
    }
    if (fr < 0) {
        *out = gActorBoneWorldPosition(c->mdl, k);
    } else {
        void* n = gActorBoneAt(c->mdl, k);
        gActorBonesSetFlags(c->mdl, 0x10000000);
        gAnimNodeAncestorsClearFlags(n, 0x10000000);
        f32 old = c->mdl->frame;
        c->mdl->frame = fr;
        gActorPoseUpdateNoSkin(c->mdl);
        *out = gActorBoneWorldPosition(c->mdl, k);
        c->mdl->frame = old;
        gActorPoseUpdateNoSkin(c->mdl);
        gActorBonesClearFlagsFromChain(c->mdl, 0x10000000);
    }
    if (raw) fn_80312344(&save, (u8*)c->mdl + 0x10);
    return 1;
}
}
