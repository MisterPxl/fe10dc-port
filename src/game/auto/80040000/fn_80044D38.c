#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * muTransformSpawn(void *, void *);
#else
M2C_UNK muTransformSpawn();
#endif
#if TARGET_PC
FE10_PROTO s32 unitHoldsTransformItem(void *);
#else
s32 unitHoldsTransformItem();
#endif
extern u8 lbl_803CA870[0x130];

#if TARGET_PC
void unitTransformResolveBoth(s8 *arg0) /* host: the running Proc* (process-script callback) */
#else
void unitTransformResolveBoth(s32 arg0)
#endif
{
#if TARGET_PC
    if ((M2C_FIELD(((s8 *)fe10_p32(M2C_FIELD(lbl_803CA870, u32 *, 0))), s32 *, 0x10C) & 0x800000) && (unitHoldsTransformItem(((s8 *)fe10_p32(M2C_FIELD(lbl_803CA870, u32 *, 0)))) == 0)) {
        muTransformSpawn(((s8 *)fe10_p32(M2C_FIELD(lbl_803CA870, u32 *, 0))), arg0);
    }
    if ((M2C_FIELD(((s8 *)fe10_p32(M2C_FIELD(lbl_803CA870, u32 *, 4))), s32 *, 0x10C) & 0x800000) && (unitHoldsTransformItem(((s8 *)fe10_p32(M2C_FIELD(lbl_803CA870, u32 *, 4)))) == 0)) {
        muTransformSpawn(((s8 *)fe10_p32(M2C_FIELD(lbl_803CA870, u32 *, 4))), arg0);
    }
#else
    if ((M2C_FIELD(M2C_FIELD(lbl_803CA870, s8 **, 0), s32 *, 0x10C) & 0x800000) && (unitHoldsTransformItem() == 0)) {
        muTransformSpawn(M2C_FIELD(lbl_803CA870, s8 **, 0), arg0);
    }
    if ((M2C_FIELD(M2C_FIELD(lbl_803CA870, s8 **, 4), s32 *, 0x10C) & 0x800000) && (unitHoldsTransformItem() == 0)) {
        muTransformSpawn(M2C_FIELD(lbl_803CA870, s8 **, 4), arg0);
    }
#endif
}
