#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
s8 * gActorOwnerMeshData(void *);
s32 gModelMaterialsSelect(s8*, s32, s32);
#if TARGET_PC
FE10_PROTO void gParticleSystemDrawIfPresent(void *);
FE10_PROTO int gParticleFirstPartDraw(void *, int);
FE10_PROTO void gModelLayerDraw(unsigned int *, int);
#else
M2C_UNK gParticleSystemDrawIfPresent();
s32 gParticleFirstPartDraw();
M2C_UNK gModelLayerDraw();
#endif

void gModelFlag4MaterialsDraw(s8 *arg0) {
    s8 *temp_r31;

    temp_r31 = gActorOwnerMeshData(arg0);
    if (gModelMaterialsSelect(temp_r31, 4, 0x400) > 0) {
        if (((s32) M2C_FIELD(temp_r31, s32 *, 0x3C) != 0) && (gParticleFirstPartDraw(arg0, 1) == 0)) {
            gModelLayerDraw(arg0, 1);
        }
        if (((s32) M2C_FIELD(temp_r31, s32 *, 0x40) != 0) && (gParticleFirstPartDraw(arg0, 2) == 0)) {
            gModelLayerDraw(arg0, 2);
        }
        if (((s32) M2C_FIELD(temp_r31, s32 *, 0x44) != 0) && (gParticleFirstPartDraw(arg0, 3) == 0)) {
            gModelLayerDraw(arg0, 3);
        }
        if ((s32) M2C_FIELD(arg0, s32 *, 0x54) != 0) {
            gParticleSystemDrawIfPresent(arg0);
        }
    }
    gModelMaterialsSelect(temp_r31, 0, 4);
}

