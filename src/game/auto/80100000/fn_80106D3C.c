#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO unsigned char streamReadU8(char *);
FE10_PROTO int streamReadU16Be(void *);
#else
s8 streamReadU8();
s16 streamReadU16Be();
#endif

#if TARGET_PC
void unitSubRecordRead(s8 *arg0, s8 *arg1) /* host: stream pointer (tools/port/streamarg.py) */
#else
void unitSubRecordRead(s8 *arg0, s32 arg1)
#endif
{
    M2C_FIELD(arg0, s16 *, 0) = streamReadU16Be(arg1);
    M2C_FIELD(arg0, s16 *, 2) = streamReadU16Be(arg1);
    M2C_FIELD(arg0, s16 *, 4) = streamReadU16Be(arg1);
    M2C_FIELD(arg0, s16 *, 6) = streamReadU16Be(arg1);
    M2C_FIELD(arg0, s16 *, 8) = streamReadU16Be(arg1);
    M2C_FIELD(arg0, s16 *, 0xA) = streamReadU16Be(arg1);
    M2C_FIELD(arg0, s8 *, 0xC) = streamReadU8(arg1);
    M2C_FIELD(arg0, s8 *, 0xD) = streamReadU8(arg1);
}
