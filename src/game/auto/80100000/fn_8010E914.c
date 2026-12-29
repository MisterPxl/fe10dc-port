#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO unsigned char streamReadU8(char *);
#else
u8 streamReadU8();
#endif
#if TARGET_PC
FE10_PROTO extern void *lbl_804CB810;
#else
extern s32 lbl_804CB810;
#endif

#if TARGET_PC
void unitLinkRead(s8 *arg0, s8 *arg1) /* host: stream pointer (tools/port/streamarg.py) */
#else
void unitLinkRead(s8 *arg0, s32 arg1)
#endif
{
    s32 var_r0;
    u8 temp_r3;

    temp_r3 = streamReadU8(arg1);
    if (temp_r3 != 0) {
        var_r0 = lbl_804CB810 + ((temp_r3 - 1) * 0x3F0);
    } else {
        var_r0 = 0;
    }
    M2C_FIELD(arg0, s32 *, 0) = var_r0;
    M2C_FIELD(arg0, u8 *, 4) = streamReadU8(arg1);
    M2C_FIELD(arg0, u8 *, 5) = streamReadU8(arg1);
    M2C_FIELD(arg0, u8 *, 6) = streamReadU8(arg1);
    M2C_FIELD(arg0, u8 *, 7) = streamReadU8(arg1);
}
