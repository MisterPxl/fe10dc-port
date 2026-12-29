#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO s32 gModelMaterialCountWithFlags(void *, s32);
FE10_PROTO void * gActorOwnerMeshData(void *);
#else
s32 gModelMaterialCountWithFlags(s32, s32);
s32 gActorOwnerMeshData(void *);
#endif
void sceneCallbackRegister(int, int, void*, void*);
extern u8 gModelFlag4MaterialsDraw[0xf4];
void gModelFlag4MaterialsQueue(u8 *arg0) {
    if (arg0[0xB] != 0) {
        if (gModelMaterialCountWithFlags(gActorOwnerMeshData(arg0), 4) != 0) {
            sceneCallbackRegister(5, arg0[0x82], gModelFlag4MaterialsDraw, arg0);
        }
    }
}
