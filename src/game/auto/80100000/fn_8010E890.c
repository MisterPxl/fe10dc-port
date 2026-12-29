#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void streamWriteU8(char *, char);
#else
M2C_UNK streamWriteU8();
#endif

#if TARGET_PC
void unitLinkWrite(s8 *arg0, s8 *arg1) /* host: stream pointer (tools/port/streamarg.py) */
#else
void unitLinkWrite(s8 *arg0, s32 arg1)
#endif
{
    u8 var_r4;
    s8 *temp_r5;

#if TARGET_PC
    temp_r5 = ((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0)));
#else
    temp_r5 = M2C_FIELD(arg0, s8 **, 0);
#endif
    if (temp_r5 != NULL) {
        var_r4 = M2C_FIELD(temp_r5, u8 *, 0xFC);
    } else {
        var_r4 = 0;
    }
    streamWriteU8(arg1, var_r4);
    streamWriteU8(arg1, M2C_FIELD(arg0, u8 *, 4));
    streamWriteU8(arg1, M2C_FIELD(arg0, u8 *, 5));
    streamWriteU8(arg1, M2C_FIELD(arg0, u8 *, 6));
    streamWriteU8(arg1, M2C_FIELD(arg0, u8 *, 7));
}
