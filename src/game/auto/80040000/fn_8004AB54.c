#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * menuNodeCreate(void *, void *, int);
FE10_PROTO void unitRefreshTransformItemFlag(void *);
#else
M2C_UNK menuNodeCreate();
M2C_UNK unitRefreshTransformItemFlag();
#endif
extern u8 lbl_803CAB14[0xc];
#if TARGET_PC
FE10_PROTO extern void *lbl_804CB3D8;
#else
extern s32 lbl_804CB3D8;
#endif

void actionSpawnUnitMenu(s32 arg0) {
    unitRefreshTransformItemFlag(lbl_804CB3D8);
#if TARGET_PC   /* the parent process arrives as an s32: map it */
    menuNodeCreate(lbl_803CAB14, fe10_p32((u32)arg0), 0);
#else
    menuNodeCreate(lbl_803CAB14, arg0, 0);
#endif
}
