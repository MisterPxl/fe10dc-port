#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void gModelMaterialHookRemoveByName(void *, char *, void *);
FE10_PROTO void gModelMaterialCaptureBuffersRelease(void *);
FE10_PROTO void * residentHeaderFind(void *);
FE10_PROTO void residentFileReleaseRef(void *);
#else
M2C_UNK gModelMaterialHookRemoveByName();
M2C_UNK gModelMaterialCaptureBuffersRelease();
M2C_UNK residentHeaderFind(M2C_UNK);
M2C_UNK residentFileReleaseRef();
#endif
s32 fileTableGetRefCount(M2C_UNK);
#if TARGET_PC
FE10_PROTO char * fileTableNameOfHandle(M2C_UNK);
#else
M2C_UNK fileTableNameOfHandle(M2C_UNK);
#endif

void gModelResourceRelease(
#if TARGET_PC
void *arg0
#else
s32 arg0
#endif
) {
    if (fileTableGetRefCount(fileTableNameOfHandle(residentHeaderFind(arg0))) <= 1) {
        gModelMaterialHookRemoveByName(arg0, 0, 0);
    }
    gModelMaterialCaptureBuffersRelease(arg0);
    residentFileReleaseRef(arg0);
}
