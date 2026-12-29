#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void nodeUnblock(void *);
FE10_PROTO char * messageArgSetInt(int, int, ...);
FE10_PROTO int itemSlotTotalPrice(char *, ...);
FE10_PROTO void talkWindowResetForMessage(void *);
#else
M2C_UNK nodeUnblock();
M2C_UNK messageArgSetInt();
s32 itemSlotTotalPrice();
M2C_UNK talkWindowResetForMessage();
#endif

void shopAskConfirmRareShowSecond(s8 *arg0) {
    f32 temp_f1;
    s8 *temp_r4;

#if TARGET_PC
    temp_r4 = ((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x58)));
#else
    temp_r4 = M2C_FIELD(arg0, s8 **, 0x58);
#endif
#if TARGET_PC
    temp_f1 = (f32) itemSlotTotalPrice(fe10_p32((u32)M2C_FIELD(temp_r4, s32 *, 0x44)), temp_r4);
#else
    temp_f1 = (f32) itemSlotTotalPrice(M2C_FIELD(temp_r4, s32 *, 0x44), temp_r4);
#endif
    messageArgSetInt(0, (s32) (M2C_FIELD(arg0, f32 *, 0x60) * temp_f1), temp_f1);
#if TARGET_PC
    talkWindowResetForMessage(fe10_i2p(M2C_FIELD(((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x64))), s32 *, 0x20)));
#else
    talkWindowResetForMessage(M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x64), s32 *, 0x20));
#endif
    nodeUnblock(arg0);
}
