#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO s32 gActorFindBoneByName(void *, char *);
FE10_PROTO void * procCreate(void *, void *);
FE10_PROTO void trailRecordInit(void *, void *, char *, char *);
#else
s32 gActorFindBoneByName(s32, s32);
s32 procCreate();
M2C_UNK trailRecordInit();
#endif
extern u8 lbl_80387AC8[0x38];

s32
#if TARGET_PC
*
#endif
trailCreateFromBones(
#if TARGET_PC
void *arg0, s8 *arg1, s8 *arg2, void *arg3
#else
s32 arg0, s32 arg1, s32 arg2, s32 arg3
#endif
) {
#if TARGET_PC
    void *temp_r31;
#else
    s32 temp_r31;
#endif

    if (gActorFindBoneByName(arg0, arg1) >= 0) {
        gActorFindBoneByName(arg0, arg2);
    }
    temp_r31 = procCreate(lbl_80387AC8, arg3);
    trailRecordInit(temp_r31, arg0, arg1, arg2);
    return temp_r31;
}

