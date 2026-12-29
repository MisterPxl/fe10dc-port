#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void streamWriteU8(char *, char);
FE10_PROTO void streamWriteU16(void *, unsigned short);
#else
M2C_UNK streamWriteU8();
M2C_UNK streamWriteU16();
#endif

#if TARGET_PC
void unitSubRecordWrite(s8 *arg0, s8 *arg1) /* host: stream pointer (tools/port/streamarg.py) */
#else
void unitSubRecordWrite(s8 *arg0, s32 arg1)
#endif
{
    streamWriteU16(arg1, M2C_FIELD(arg0, u16 *, 0));
    streamWriteU16(arg1, M2C_FIELD(arg0, u16 *, 2));
    streamWriteU16(arg1, M2C_FIELD(arg0, u16 *, 4));
    streamWriteU16(arg1, M2C_FIELD(arg0, u16 *, 6));
    streamWriteU16(arg1, M2C_FIELD(arg0, u16 *, 8));
    streamWriteU16(arg1, M2C_FIELD(arg0, u16 *, 0xA));
    streamWriteU8(arg1, M2C_FIELD(arg0, u8 *, 0xC));
    streamWriteU8(arg1, M2C_FIELD(arg0, u8 *, 0xD));
}
