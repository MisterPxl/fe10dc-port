#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * gActorOwnerMeshData(void *);
#else
s8 * gActorOwnerMeshData();
#endif
s32 gfxDisplayModeGet();
#if TARGET_PC
FE10_PROTO void gfxDisplayModeStore(char);
FE10_PROTO void gSceneDrawPassSet(int);
FE10_PROTO void gParticleSystemDrawIfPresent(void *);
FE10_PROTO int gParticleFirstPartDraw(void *, int);
FE10_PROTO void gModelLayerDraw(unsigned int *, int);
#else
M2C_UNK gfxDisplayModeStore();
M2C_UNK gSceneDrawPassSet();
M2C_UNK gParticleSystemDrawIfPresent();
s32 gParticleFirstPartDraw();
M2C_UNK gModelLayerDraw();
#endif

void gModelLayerDrawByMode(s32 arg0, s8 *arg1) {
    s32 temp_r30;
    s8 *temp_r31;

    temp_r31 = gActorOwnerMeshData(arg1);
    if ((s32) M2C_FIELD(arg1, u8 *, 0xB) != 0) {
        temp_r30 = gfxDisplayModeGet();
        switch (arg0) {                             /* irregular */
        case 1:
            if ((s32) M2C_FIELD(temp_r31, s32 *, 0x3C) != 0) {
                gSceneDrawPassSet(1);
                if (gParticleFirstPartDraw(arg1, 1) == 0) {
                    gModelLayerDraw(arg1, 1);
                }
            }
            break;
        case 2:
            if ((s32) M2C_FIELD(temp_r31, s32 *, 0x40) != 0) {
                gSceneDrawPassSet(2);
                if (gParticleFirstPartDraw(arg1, 2) == 0) {
                    gModelLayerDraw(arg1, 2);
                }
            }
            break;
        case 3:
            if ((s32) M2C_FIELD(temp_r31, s32 *, 0x44) != 0) {
                gSceneDrawPassSet(3);
                if (gParticleFirstPartDraw(arg1, 3) == 0) {
                    gModelLayerDraw(arg1, 3);
                }
            }
            if ((s32) M2C_FIELD(arg1, s32 *, 0x54) != 0) {
                gSceneDrawPassSet(3);
                gParticleSystemDrawIfPresent(arg1);
            }
            break;
        default:
            if ((u8) M2C_FIELD(arg1, u8 *, 0xB) != 0xFF) {
                gSceneDrawPassSet(3);
                if (((s32) M2C_FIELD(temp_r31, s32 *, 0x3C) != 0) && (gParticleFirstPartDraw(arg1, 1) == 0)) {
                    gModelLayerDraw(arg1, 1);
                }
                if (((s32) M2C_FIELD(temp_r31, s32 *, 0x40) != 0) && (gParticleFirstPartDraw(arg1, 2) == 0)) {
                    gModelLayerDraw(arg1, 2);
                }
                if (((s32) M2C_FIELD(temp_r31, s32 *, 0x44) != 0) && (gParticleFirstPartDraw(arg1, 3) == 0)) {
                    gModelLayerDraw(arg1, 3);
                }
                if ((s32) M2C_FIELD(arg1, s32 *, 0x54) != 0) {
                    gParticleSystemDrawIfPresent(arg1);
                }
            } else {
                if ((s32) M2C_FIELD(temp_r31, s32 *, 0x3C) != 0) {
                    gSceneDrawPassSet(1);
                    if (gParticleFirstPartDraw(arg1, 1) == 0) {
                        gModelLayerDraw(arg1, 1);
                    }
                }
                if ((s32) M2C_FIELD(temp_r31, s32 *, 0x40) != 0) {
                    gSceneDrawPassSet(2);
                    if (gParticleFirstPartDraw(arg1, 2) == 0) {
                        gModelLayerDraw(arg1, 2);
                    }
                }
                if ((s32) M2C_FIELD(temp_r31, s32 *, 0x44) != 0) {
                    gSceneDrawPassSet(3);
                    if (gParticleFirstPartDraw(arg1, 3) == 0) {
                        gModelLayerDraw(arg1, 3);
                    }
                }
                if ((s32) M2C_FIELD(arg1, s32 *, 0x54) != 0) {
                    gSceneDrawPassSet(3);
                    gParticleSystemDrawIfPresent(arg1);
                }
            }
            break;
        }
        gfxDisplayModeStore(temp_r30);
        gSceneDrawPassSet(temp_r30);
    }
}
