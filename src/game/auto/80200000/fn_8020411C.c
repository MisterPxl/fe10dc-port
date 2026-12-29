#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void talkWindowResetForMessage(void *, ...);
FE10_PROTO void * uiTaskWindowFindById(void *, int, int, ...);
#else
M2C_UNK talkWindowResetForMessage();
s8 * uiTaskWindowFindById();
#endif

void sellShopShowThanks(s8 *arg0) {
    s32 temp_r31;
    s8 *temp_r3;
    s8 *temp_r4;
    s8 *temp_r6;

#if TARGET_PC
    temp_r4 = ((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x48)));
#else
    temp_r4 = M2C_FIELD(arg0, s8 **, 0x48);
#endif
#if TARGET_PC
    talkWindowResetForMessage(fe10_p32((u32)M2C_FIELD(temp_r4, s32 *, 0x20)), temp_r4);
#else
    talkWindowResetForMessage(M2C_FIELD(temp_r4, s32 *, 0x20), temp_r4);
#endif
#if TARGET_PC
    temp_r6 = ((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x48)));
#else
    temp_r6 = M2C_FIELD(arg0, s8 **, 0x48);
#endif
    temp_r31 = M2C_FIELD(temp_r6, s32 *, 0x38);
    temp_r3 = uiTaskWindowFindById(arg0, -0x1000, 0, temp_r6);
    if (temp_r3 != NULL) {
        M2C_FIELD(temp_r3, s32 *, 0x64) = temp_r31;
    }
}
