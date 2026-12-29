#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void muDropSpawn(s8*, void *, s32, s32, void *);
FE10_PROTO void unitDropCarriedPartner(void *, char, char, int);
#else
void muDropSpawn(s8*, s32, s32, s32, s32);
M2C_UNK unitDropCarriedPartner();
#endif
extern u8 lbl_803CA870[0x130];

#if TARGET_PC
void getoffPitfallDropPartnerStep(s8 *arg0) /* host: the running Proc* (process-script callback) */
#else
void getoffPitfallDropPartnerStep(s32 arg0)
#endif
{
    s32 temp_r29;
    s32 a;
    s32 b;

#if TARGET_PC
    temp_r29 = M2C_FIELD(((s8 *)fe10_p32(M2C_FIELD(lbl_803CA870, u32 *, 0))), s32 *, 0xF8);
#else
    temp_r29 = M2C_FIELD(M2C_FIELD(lbl_803CA870, s8 **, 0), s32 *, 0xF8);
#endif
    M2C_FIELD(lbl_803CA870, s32 *, 4) = temp_r29;
#if TARGET_PC
    unitDropCarriedPartner(((s8 *)fe10_p32(M2C_FIELD(lbl_803CA870, u32 *, 0))), (s8) M2C_FIELD(lbl_803CA870, u8 *, 0x13), (s8) M2C_FIELD(lbl_803CA870, u8 *, 0x14), 1);
#else
    unitDropCarriedPartner(M2C_FIELD(lbl_803CA870, s8 **, 0), (s8) M2C_FIELD(lbl_803CA870, u8 *, 0x13), (s8) M2C_FIELD(lbl_803CA870, u8 *, 0x14), 1);
#endif
    a = M2C_FIELD(lbl_803CA870, s8 *, 0x13);
    b = M2C_FIELD(lbl_803CA870, s8 *, 0x14);
#if TARGET_PC
    muDropSpawn(((s8 *)fe10_p32(M2C_FIELD(lbl_803CA870, u32 *, 0))), fe10_i2p(temp_r29), a, b, arg0);
#else
    muDropSpawn(M2C_FIELD(lbl_803CA870, s8 **, 0), temp_r29, a, b, arg0);
#endif
}

