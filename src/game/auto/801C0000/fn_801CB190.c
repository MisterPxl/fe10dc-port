#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void gActorSetAlpha(void *, unsigned char, ...);
#else
M2C_UNK gActorSetAlpha();
#endif

void procBuildFadeDtor(s8 *arg0) {
    s32 temp_r5;

#if TARGET_PC   /* proc +0x30 is a 32-bit slot (sceneryEntryHide stores fe10_c32) */
    gActorSetAlpha((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x30)) + 0x14, M2C_FIELD(arg0, u8 *, 0x3D));
#else
    temp_r5 = M2C_FIELD(arg0, s32 *, 0x30);
    gActorSetAlpha(temp_r5 + 0x14, M2C_FIELD(arg0, u8 *, 0x3D), temp_r5);
#endif
}
