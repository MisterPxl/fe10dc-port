#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void residentFileReleaseRef(void *);
#else
M2C_UNK residentFileReleaseRef();
#endif
#if TARGET_PC
FE10_PROTO extern void *lbl_804CB704;
FE10_PROTO extern void *lbl_804CB708;
#else
extern s32 lbl_804CB704;
extern s32 lbl_804CB708;
#endif

void languageResourceRelease(void) {
    if ((s32) lbl_804CB704 != 0) {
        residentFileReleaseRef(lbl_804CB704);
        lbl_804CB704 = 0;
    }
    if ((s32) lbl_804CB708 != 0) {
        residentFileReleaseRef(lbl_804CB708);
        lbl_804CB708 = 0;
    }
}

