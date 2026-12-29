#include "game/names.h"
#include "game/rG_800A3D88/types.h"

// Battle character: refresh the skinning matrices of one of two named bones.
extern "C" {
#if TARGET_PC
struct ChrU { u8 p[0x30]; FE10_P32(void) mdl; u8 p34[0x50 - 0x34]; u32 m50; };
#else
struct ChrU { u8 p[0x30]; void* mdl; u8 p34[0x50 - 0x34]; u32 m50; };
#endif
extern char lbl_803657E8[];
#define STR(n) (lbl_803657E8 + (n))
int gActorFindBoneByName(void*, const char*);
void* gActorOwnerSkeleton(void*);
void* gAnimSkeletonNodeAt(void*, int);
void* gActorInheritedPoseMatrices(void*);
void* gActorInheritedBoneMatrices(void*);
void gAnimNodeWorldToLocalMatrices(void*, void*);
void gAnimNodeSubtreeHide(void*, void*);
void gAnimNodeWorldMatricesBuild(void*, void*, void*);
static inline void* Bone(ChrU* c, const char* n) {
    int k = gActorFindBoneByName(c->mdl, n);
    if (k < 0) return NULL;
    return gAnimSkeletonNodeAt(gActorOwnerSkeleton(c->mdl), k);
}
void fxEntityBoneVisibilityUpdate(ChrU* c) {
void* b;
void* m1;
void* m2;
void* n1;
void* n2;
    if (c->m50 & 0x20000) {
        b = Bone(c, STR(0x274));
        if (b != NULL) {
            m1 = gActorInheritedPoseMatrices(c->mdl);
            m2 = gActorInheritedBoneMatrices(c->mdl);
            gAnimNodeWorldToLocalMatrices(b, m1);
            gAnimNodeSubtreeHide(b, m1);
            gAnimNodeWorldMatricesBuild(b, m1, m2);
        }
    } else {
        b = Bone(c, STR(0x279));
        if (b != NULL) {
            n1 = gActorInheritedPoseMatrices(c->mdl);
            n2 = gActorInheritedBoneMatrices(c->mdl);
            gAnimNodeWorldToLocalMatrices(b, n1);
            gAnimNodeSubtreeHide(b, n1);
            gAnimNodeWorldMatricesBuild(b, n1, n2);
        }
    }
}
}
