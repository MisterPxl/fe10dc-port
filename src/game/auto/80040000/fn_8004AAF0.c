#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * menuNodeCreate(void *, void *, int);
#else
M2C_UNK menuNodeCreate();
#endif
extern u8 lbl_803CAAA4[0xc];

void actionOpenIntrConfirmMenu(s32 arg0) {
#if TARGET_PC   /* the parent process arrives as an s32: map it */
    menuNodeCreate(lbl_803CAAA4, fe10_p32((u32)arg0), 0);
#else
    menuNodeCreate(lbl_803CAAA4, arg0, 0);
#endif
}
