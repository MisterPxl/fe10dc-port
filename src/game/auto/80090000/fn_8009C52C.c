#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * effectNodeCreateByName(char *, void *, ...);
#else
s8 * effectNodeCreateByName();
#endif
extern u8 lbl_80364968[0x48];

#if TARGET_PC
void eventFinEffectStart(s8 *arg0) /* host: the running Proc* (process-script callback) */
#else
void eventFinEffectStart(s32 arg0)
#endif
{
    s8 *temp_r3;
    s8 *temp_r3_2;

    temp_r3 = effectNodeCreateByName(lbl_80364968 + 0xC, arg0, lbl_80364968);
    if (temp_r3 != NULL) {
#if TARGET_PC
        temp_r3_2 = ((s8 *)fe10_p32(M2C_FIELD(temp_r3, u32 *, 0x30)));
#else
        temp_r3_2 = M2C_FIELD(temp_r3, s8 **, 0x30);
#endif
        M2C_FIELD(temp_r3_2, s32 *, 0x18) = (s32) (M2C_FIELD(temp_r3_2, s32 *, 0x18) | 4);
    }
}
