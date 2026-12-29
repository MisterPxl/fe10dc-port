#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void * uiTaskWindowFindById(void *, int, int);
FE10_PROTO void procFlipForgeCardSpawn(unsigned char *, char, int, void *, int);
FE10_PROTO int soundSfxStart(char *, float);
#else
s8 * uiTaskWindowFindById();
M2C_UNK procFlipForgeCardSpawn();
M2C_UNK soundSfxStart();
#endif
extern u8 lbl_80372600[0xa8];
extern f32 lbl_804CFF58;

#if TARGET_PC
void forgeShopCardConfirmFlip(s8 *arg0) /* host: the running Proc* (process-script callback) */
#else
void forgeShopCardConfirmFlip(s32 arg0)
#endif
{
    s8 *temp_r3;

    temp_r3 = uiTaskWindowFindById(arg0, 0xC, 0);
#if TARGET_PC
    procFlipForgeCardSpawn(fe10_p32((u32)M2C_FIELD((temp_r3 + (M2C_FIELD(temp_r3, s16 *, 0x6A) * 4)), s32 *, 0x4C)), 2, 0x78, arg0, 1);
#else
    procFlipForgeCardSpawn(M2C_FIELD((temp_r3 + (M2C_FIELD(temp_r3, s16 *, 0x6A) * 4)), s32 *, 0x4C), 2, 0x78, arg0, 1);
#endif
    soundSfxStart(lbl_80372600 + 0x8F, lbl_804CFF58);
}

