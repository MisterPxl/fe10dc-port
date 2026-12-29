#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void streamWriteU8(char *, char);
FE10_PROTO void streamWriteBytes(char *, int, void *);
#else
M2C_UNK streamWriteU8();
M2C_UNK streamWriteBytes();
#endif

#if TARGET_PC
void saveWriteActionRecord(s8 *arg0, s8 *arg1) /* host: stream pointer (tools/port/streamarg.py) */
#else
void saveWriteActionRecord(s8 *arg0, s32 arg1)
#endif
{
    s8 *temp_r3;
    s8 *temp_r5;

#if TARGET_PC
    temp_r5 = ((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0)));
#else
    temp_r5 = M2C_FIELD(arg0, s8 **, 0);
#endif
    if (temp_r5 != NULL) {
        streamWriteU8(arg1, M2C_FIELD(temp_r5, u8 *, 0xFC));
    } else {
        streamWriteU8(arg1, 0U);
    }
#if TARGET_PC
    temp_r3 = ((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 4)));
#else
    temp_r3 = M2C_FIELD(arg0, s8 **, 4);
#endif
    if (temp_r3 != NULL) {
        streamWriteU8(arg1, M2C_FIELD(temp_r3, u8 *, 0xFC));
    } else {
        streamWriteU8(arg1, 0U);
    }
    streamWriteU8(arg1, M2C_FIELD(arg0, u8 *, 0xC));
    streamWriteU8(arg1, M2C_FIELD(arg0, u8 *, 0xD));
    streamWriteU8(arg1, M2C_FIELD(arg0, u8 *, 0xE));
    streamWriteU8(arg1, M2C_FIELD(arg0, u8 *, 0xF));
    streamWriteU8(arg1, M2C_FIELD(arg0, u8 *, 0x10));
    streamWriteU8(arg1, M2C_FIELD(arg0, u8 *, 0x11));
    streamWriteU8(arg1, M2C_FIELD(arg0, u8 *, 0x12));
    streamWriteU8(arg1, M2C_FIELD(arg0, u8 *, 0x13));
    streamWriteU8(arg1, M2C_FIELD(arg0, u8 *, 0x14));
    streamWriteU8(arg1, M2C_FIELD(arg0, u8 *, 0x15));
    streamWriteU8(arg1, M2C_FIELD(arg0, u8 *, 0x16));
    streamWriteBytes(arg1, 1, arg0 + 0x17);
    streamWriteBytes(arg1, 0x10, arg0 + 0x18);
    streamWriteBytes(arg1, 1, arg0 + 0x28);
}
