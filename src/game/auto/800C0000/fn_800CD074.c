#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO unsigned char widescreenFlagGet(void);
#else
s32 widescreenFlagGet();
#endif
extern f32 lbl_804CD678;
extern f32 lbl_804CD67C;

s32 tileSprite32DrawWidth(void) {
    f32 var_f0;

    if (widescreenFlagGet() != 0) {
        var_f0 = lbl_804CD678;
    } else {
        var_f0 = lbl_804CD67C;
    }
    return (s32) var_f0;
}
