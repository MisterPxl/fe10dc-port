#include "game/names.h"
#include "game/auto/m2c_prelude.h"
s32 fn_8031F6BC();
M2C_UNK fn_8031FF98();
extern u8 lbl_803BFEF8[0x318];

void soundUpdateThreadCancel(void) {
    if (fn_8031F6BC(lbl_803BFEF8) == 0) {
        fn_8031FF98(lbl_803BFEF8);
    }
}
