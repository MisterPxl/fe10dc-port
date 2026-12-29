#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO int soundRequestDoneByName(char *);
#else
s32 soundRequestDoneByName();
#endif
M2C_UNK soundParamsRampUpdate();
M2C_UNK fn_80330018();
extern u8 lbl_80361098[0x50];
extern s8 lbl_804CB0F8;
extern s32 lbl_804CB700;

void soundUpdateThreadMain(void) {
    goto loop_2;
block_1:
    fn_80330018();
loop_2:
    if (soundRequestDoneByName(lbl_80361098) == 0) {
        goto block_1;
    }
    lbl_804CB0F8 = 1;
loop_4:
    if (lbl_804CB700 & 0x100000) {
        goto block_6;
    }
    soundParamsRampUpdate();
block_6:
    fn_80330018();
    goto loop_4;
}
