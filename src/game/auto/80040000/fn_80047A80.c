#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO int itemUseEffectApplyScript(void *, void *, void *);
#else
M2C_UNK itemUseEffectApplyScript();
#endif
extern u8 lbl_803CA870[0x130];

#if TARGET_PC
void unitSelectedItemUseEffectStart(s8 *arg0) /* host: the running Proc* (process-script callback) */
#else
void unitSelectedItemUseEffectStart(s32 arg0)
#endif
{
#if TARGET_PC
    itemUseEffectApplyScript(fe10_p32((u32)M2C_FIELD(lbl_803CA870, s32 *, 0)), fe10_p32((u32)M2C_FIELD(((s8 *)fe10_p32((u32)M2C_FIELD(lbl_803CA870, s32 *, 0)) + ((s8) M2C_FIELD(lbl_803CA870, u8 *, 0xE) * 0x28)), s32 *, 0x1BC)), arg0);
#else
    itemUseEffectApplyScript(M2C_FIELD(lbl_803CA870, s32 *, 0), M2C_FIELD((M2C_FIELD(lbl_803CA870, s32 *, 0) + ((s8) M2C_FIELD(lbl_803CA870, u8 *, 0xE) * 0x28)), s32 *, 0x1BC), arg0);
#endif
}

