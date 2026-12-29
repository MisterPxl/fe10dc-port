#include "game/names.h"
#include "game/auto/m2c_prelude.h"
s32 fn_8031D34C();
extern u8 lbl_804230E8[0x38];

s32 moviePopDecodedPictureSet(s32 arg0) {
#if TARGET_PC   /* OSReceiveMessage stores a host pointer (8 bytes); the low word is the Wii address */
    intptr_t sp8;
#else
    s32 sp8;
#endif

    if (fn_8031D34C(lbl_804230E8, &sp8, arg0) == 1) {
        return sp8;
    }
    return 0;
}
