#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void procScriptGotoState(void *, int);
FE10_PROTO void talkWindowResetForMessage(void *);
FE10_PROTO void * uiTaskWindowFindById(void *, int, int, ...);
#else
M2C_UNK procScriptGotoState();
M2C_UNK talkWindowResetForMessage();
s8 * uiTaskWindowFindById();
#endif
extern u8 lbl_803CA870[0x130];

void shopQuantityConfirmAnswerSecond(s8 *arg0) {
    s32 temp_r31;
    s8 *temp_r3;
    s8 *temp_r6;

    switch ((s32) M2C_FIELD(lbl_803CA870, u8 *, 0xC)) { /* irregular */
    case 0x81:
#if TARGET_PC
        talkWindowResetForMessage(fe10_i2p(M2C_FIELD(((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x64))), s32 *, 0x28)));
#else
        talkWindowResetForMessage(M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x64), s32 *, 0x28));
#endif
        return;
    case 0x80:
#if TARGET_PC
        talkWindowResetForMessage(fe10_i2p(M2C_FIELD(((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x64))), s32 *, 0x14)));
#else
        talkWindowResetForMessage(M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x64), s32 *, 0x14));
#endif
#if TARGET_PC
        temp_r6 = ((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x64)));
#else
        temp_r6 = M2C_FIELD(arg0, s8 **, 0x64);
#endif
        temp_r31 = M2C_FIELD(temp_r6, s32 *, 0x64);
        temp_r3 = uiTaskWindowFindById(arg0, -0x1000, 0, temp_r6);
        if (temp_r3 != NULL) {
            M2C_FIELD(temp_r3, s32 *, 0x64) = temp_r31;
        }
        procScriptGotoState(arg0, 8);
        return;
    }
}
