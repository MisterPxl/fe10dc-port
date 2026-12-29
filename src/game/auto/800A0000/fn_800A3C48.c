#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * procCreate(void *, void *);
#else
M2C_UNK procCreate();
#endif
M2C_UNK pauseToggle();
#if TARGET_PC
FE10_PROTO void * menuNodeCreate(void *, void *, int);
#else
M2C_UNK menuNodeCreate();
#endif
extern u8 lbl_80381EB8[0x10];
extern u8 lbl_803E50C0[0x10];
extern s8 lbl_804CB630;
extern s32 lbl_804CB700;

void tutorialListMenuOpen(s8 *arg0) {
    M2C_FIELD(arg0, s32 *, 0x6C) = (s32) lbl_804CB700;
    pauseToggle();
    lbl_804CB630 = 0x63;
    menuNodeCreate(lbl_803E50C0, arg0, 0);
    procCreate(lbl_80381EB8, arg0);
}
