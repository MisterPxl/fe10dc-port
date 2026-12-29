#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * gActorOwnerMeshData(void *);
FE10_PROTO int gModelMaterialHookAddByName(void *, char *, void *, void *);
#else
M2C_UNK gActorOwnerMeshData(void *);
M2C_UNK gModelMaterialHookAddByName();
#endif
extern u8 cc0TextureRecordDrawMaterial[0x30c];
extern u8 lbl_80367F40[0x28];

void cc0TextureRecord(
#if TARGET_PC
s8 *arg0, void *arg1
#else
s8 *arg0, s32 arg1
#endif
) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, s32 *, 0x88) = arg1;
        gModelMaterialHookAddByName(gActorOwnerMeshData(arg0), lbl_80367F40 + 0x20, cc0TextureRecordDrawMaterial, 1);
    }
}
