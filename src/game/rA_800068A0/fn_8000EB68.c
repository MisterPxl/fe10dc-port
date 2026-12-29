#include "game/names.h"
#include "game/rA_800068A0/types.h"

/* GModel resource acquire/release (same pattern as GAnim_Get in
 * fn_8000BD3C.c; gAnimSkeletonRelocate relocates the model data). */

typedef struct GModel GModel;

extern GModel* fileLoadByName(void* res, u32 x);
#if TARGET_PC
extern FE10_PROTO void fileTableReleaseByHandle(unsigned int);
#else
extern void fileTableReleaseByHandle(void* res);
#endif
extern u32 fileTableGetFlags(void* res);
extern void fileTableSetFlags(void* res, u32 flags);
extern void gAnimSkeletonRelocate(GModel* m);

/* GModel_Get */
GModel* gAnimSkeletonOpenDefault(void* res) {
    GModel* m = fileLoadByName(res, 0);
    if (!(fileTableGetFlags(res) & 0x400000)) {
        gAnimSkeletonRelocate(m);
        fileTableSetFlags(res, 0x400000);
    }
    return m;
}

/* GModel_GetEx */
GModel* gAnimSkeletonOpen(void* res, u32 x) {
    GModel* m = fileLoadByName(res, x);
    if (!(fileTableGetFlags(res) & 0x400000)) {
        gAnimSkeletonRelocate(m);
        fileTableSetFlags(res, 0x400000);
    }
    return m;
}

/* GModel_Release */
void gAnimSkeletonClose(GModel* m) {
#if TARGET_PC
    fileTableReleaseByHandle(fe10_c32(m));
#else
    fileTableReleaseByHandle(m);
#endif
}
