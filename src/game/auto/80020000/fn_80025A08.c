#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void actionStateSet(char *, char);
FE10_PROTO int gameFlagNameIsSet(char *, ...);
FE10_PROTO void * menuNodeCreate(void *, void *, int);
#else
M2C_UNK actionStateSet();
s32 gameFlagNameIsSet();
M2C_UNK menuNodeCreate();
#endif
extern u8 lbl_80361260[0xa8];
extern u8 lbl_803CA870[0x130];
extern u8 lbl_804CB160[0x8];

s32 mapMenuOpenUnlessHidden(s32 arg0) {
    if (gameFlagNameIsSet(lbl_80361260 + 0x91, lbl_80361260) != 0) {
        return 0;
    }
    actionStateSet(lbl_803CA870, 0);
#if TARGET_PC   /* the parent process arrives as an s32: map it */
    menuNodeCreate(lbl_804CB160, fe10_p32((u32)arg0), 0);
#else
    menuNodeCreate(lbl_804CB160, arg0, 0);
#endif
    return 1;
}
