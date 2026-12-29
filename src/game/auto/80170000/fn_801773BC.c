#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void * procCreate(void *, void *);
FE10_PROTO void * procFindChildByOwner(void *, void *);
#else
s8 * procCreate();
s32 procFindChildByOwner();
#endif
extern u8 lbl_80387A58[0x20];

void
#if TARGET_PC
*
#endif
procTreeSpawn(
#if TARGET_PC
void *arg0
#else
s32 arg0
#endif
) {
    s8 *t;
#if TARGET_PC
    t = procFindChildByOwner(lbl_80387A58, arg0);
    if (t == 0) {
        t = procCreate(lbl_80387A58, arg0);
        M2C_FIELD(t, s32 *, 0x30) = 0;
    }
    return t;
#else
    if (procFindChildByOwner(lbl_80387A58, arg0) == 0) {
        t = procCreate(lbl_80387A58, arg0);
        M2C_FIELD(t, s32 *, 0x30) = 0;
    }
#endif
}

