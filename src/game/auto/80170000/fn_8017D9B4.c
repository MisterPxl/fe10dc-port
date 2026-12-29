#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO int gActorFindBoneByName(void *, char *);
FE10_PROTO void * gAnimAncestorFindEntry(void *, char *);
FE10_PROTO void * procCreate(void *, void *);
#else
s32 gActorFindBoneByName();
s32 gAnimAncestorFindEntry();
s8 * procCreate();
#endif
extern u8 lbl_8036B4C8[0x150];
extern u8 lbl_80387B88[0x28];

void waveWaterSpawn(
#if TARGET_PC
void *arg0, void *arg1
#else
s32 arg0, s32 arg1
#endif
) {
    if ((gActorFindBoneByName(arg0, lbl_8036B4C8 + 0xC8) >= 0) && (gAnimAncestorFindEntry(arg0, lbl_8036B4C8 + 0xC8) != 0)) {
        M2C_FIELD(procCreate(lbl_80387B88, arg1), s32 *, 0x30) = arg0;
    }
}

