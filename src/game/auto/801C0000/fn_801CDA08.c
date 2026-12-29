#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void * effectNodeCreateByName(char *, void *, ...);
FE10_PROTO void effectSetSlotAlt(char *, int, void *);
FE10_PROTO void effectFadeInStart(unsigned char *, int, ...);
#else
s8 * effectNodeCreateByName();
M2C_UNK effectSetSlotAlt();
M2C_UNK effectFadeInStart();
#endif
extern u8 effectHandPowderFollowHand[0x74];
extern u8 lbl_8036EA00[0x40];

void effectHandPowderSpawn(s32 arg0) {
    s8 *temp_r3;
    s8 *temp_r5;
    s8 *temp_r6;

#if TARGET_PC
    temp_r3 = effectNodeCreateByName(lbl_8036EA00 + 7, fe10_i2p(arg0), lbl_8036EA00);
#else
    temp_r3 = effectNodeCreateByName(lbl_8036EA00 + 7, arg0, lbl_8036EA00);
#endif
    if (temp_r3 != NULL) {
#if TARGET_PC
        effectSetSlotAlt(temp_r3, 0, fe10_i2p(arg0));
#else
        effectSetSlotAlt(temp_r3, 0, arg0);
#endif
#if TARGET_PC
        M2C_FIELD(((s8 *)fe10_p32(M2C_FIELD(temp_r3, u32 *, 0x30))), u32 *, 0x9C) = fe10_c32((const void*)(effectHandPowderFollowHand));
#else
        M2C_FIELD(M2C_FIELD(temp_r3, s8 **, 0x30), M2C_UNK **, 0x9C) = effectHandPowderFollowHand;
#endif
#if TARGET_PC
        temp_r6 = ((s8 *)fe10_p32(M2C_FIELD(temp_r3, u32 *, 0x30)));
#else
        temp_r6 = M2C_FIELD(temp_r3, s8 **, 0x30);
#endif
        M2C_FIELD(temp_r6, s32 *, 0x18) = (s32) (M2C_FIELD(temp_r6, s32 *, 0x18) | 4);
#if TARGET_PC
        temp_r5 = ((s8 *)fe10_p32(M2C_FIELD(temp_r3, u32 *, 0x30)));
#else
        temp_r5 = M2C_FIELD(temp_r3, s8 **, 0x30);
#endif
        M2C_FIELD(temp_r5, s16 *, 4) = 3;
        effectFadeInStart(temp_r3, -1, temp_r5, temp_r6);
    }
}

