#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void actionResultApplyByKind(void *, void *);
#else
M2C_UNK actionResultApplyByKind();
#endif
M2C_UNK aiRecomputeFlagsForUnit(s8 *);
extern u8 lbl_803CA870[0x130];

#if TARGET_PC
void aiRecomputeFlagsAfterAction(s8 *arg0) /* host: the running Proc* (process-script callback) */
#else
void aiRecomputeFlagsAfterAction(s32 arg0)
#endif
{
    actionResultApplyByKind(lbl_803CA870, arg0);
#if TARGET_PC
    if (((s8 *) ((s8 *)fe10_p32(M2C_FIELD(lbl_803CA870, u32 *, 0))) != NULL) && ((s32) M2C_FIELD(((s8 *)fe10_p32(M2C_FIELD(lbl_803CA870, u32 *, 0))), s32 *, 0xEC) != 0))
#else
    if (((s8 *) M2C_FIELD(lbl_803CA870, s8 **, 0) != NULL) && ((s32) M2C_FIELD(M2C_FIELD(lbl_803CA870, s8 **, 0), s32 *, 0xEC) != 0))
#endif
    {
#if TARGET_PC
        aiRecomputeFlagsForUnit(((s8 *)fe10_p32(M2C_FIELD(lbl_803CA870, u32 *, 0))));
#else
        aiRecomputeFlagsForUnit(M2C_FIELD(lbl_803CA870, s8 **, 0));
#endif
    }
#if TARGET_PC
    if (((s8 *) ((s8 *)fe10_p32(M2C_FIELD(lbl_803CA870, u32 *, 4))) != NULL) && ((s32) M2C_FIELD(((s8 *)fe10_p32(M2C_FIELD(lbl_803CA870, u32 *, 4))), s32 *, 0xEC) != 0))
#else
    if (((s8 *) M2C_FIELD(lbl_803CA870, s8 **, 4) != NULL) && ((s32) M2C_FIELD(M2C_FIELD(lbl_803CA870, s8 **, 4), s32 *, 0xEC) != 0))
#endif
    {
#if TARGET_PC
        aiRecomputeFlagsForUnit(((s8 *)fe10_p32(M2C_FIELD(lbl_803CA870, u32 *, 4))));
#else
        aiRecomputeFlagsForUnit(M2C_FIELD(lbl_803CA870, s8 **, 4));
#endif
    }
}
