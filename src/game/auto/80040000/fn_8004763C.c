#include "game/names.h"
#include "game/auto/m2c_prelude.h"
s8 ** battleUnitSecondSlotPtr();
#if TARGET_PC
FE10_PROTO void weaponLevelUpNotice(char, void *, char, char, char);
FE10_PROTO int skillTableHasName(void *, void *);
FE10_PROTO void unitGrantClassWeapon(void *);
#else
M2C_UNK weaponLevelUpNotice();
s32 skillTableHasName();
M2C_UNK unitGrantClassWeapon();
#endif
extern u8 lbl_803C8E80[0x1648];
#if TARGET_PC
FE10_PROTO extern void *lbl_804CA4E8;
#else
extern s32 lbl_804CA4E8;
#endif

#if TARGET_PC
s32 weaponRankUpNoticeShowForPlayerFighter(s8 *arg0) /* host: the running Proc* (process-script callback) */
#else
s32 weaponRankUpNoticeShowForPlayerFighter(s32 arg0)
#endif
{
    M2C_UNK *temp_r5;
    M2C_UNK *var_r30;
    u8 var_r0;
    s8 *temp_r3;

    temp_r5 = lbl_803C8E80 + 0x4A0;
    var_r30 = NULL;
#if TARGET_PC
    if (((s32) M2C_FIELD(((s8 *)fe10_p32(M2C_FIELD(lbl_803C8E80, u32 *, 0xF4))), u8 *, 8) == 0) && ((s32) M2C_FIELD(lbl_803C8E80, u8 *, 0x47A) != 0))
#else
    if (((s32) M2C_FIELD(M2C_FIELD(lbl_803C8E80, s8 **, 0xF4), u8 *, 8) == 0) && ((s32) M2C_FIELD(lbl_803C8E80, u8 *, 0x47A) != 0))
#endif
    {
        var_r30 = lbl_803C8E80;
    }
#if TARGET_PC
    if (!(M2C_FIELD(lbl_803C8E80, s32 *, 0x15EC) & 1) && ((s32) M2C_FIELD(((s8 *)fe10_p32(M2C_FIELD(temp_r5, u32 *, 0xF4))), u8 *, 8) == 0) && ((s32) M2C_FIELD(temp_r5, u8 *, 0x47A) != 0))
#else
    if (!(M2C_FIELD(lbl_803C8E80, s32 *, 0x15EC) & 1) && ((s32) M2C_FIELD(M2C_FIELD(temp_r5, s8 **, 0xF4), u8 *, 8) == 0) && ((s32) M2C_FIELD(temp_r5, u8 *, 0x47A) != 0))
#endif
    {
        var_r30 = temp_r5;
    }
    if (var_r30 == NULL) {
        return 0;
    }
    if ((s8) M2C_FIELD(var_r30, u8 *, 0x114) == 0) {
        return 0;
    }
    if (skillTableHasName(FE10_I2P(M2C_FIELD(var_r30, s32 *, 0x3F0) + 0x12C), lbl_804CA4E8) != 0) {
#if TARGET_PC
        unitGrantClassWeapon(fe10_p32((u32)M2C_FIELD(var_r30, s32 *, 0x3F0)));
#else
        unitGrantClassWeapon(M2C_FIELD(var_r30, s32 *, 0x3F0));
#endif
    }
#if TARGET_PC   /* the item slot's data pointer is a 32-bit word */
    temp_r3 = fe10_p32(*(u32*)battleUnitSecondSlotPtr(var_r30));
#else
    temp_r3 = *battleUnitSecondSlotPtr(var_r30);
#endif
    if (temp_r3 != NULL) {
        var_r0 = M2C_FIELD(temp_r3, u8 *, 0x12);
    } else {
        var_r0 = 0x13;
    }
    weaponLevelUpNotice((s8) var_r0, arg0, -1, -1, -1);
    return 1;
}
