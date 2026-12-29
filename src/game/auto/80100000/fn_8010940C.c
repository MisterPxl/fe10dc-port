#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void streamWriteU8(char *, char);
FE10_PROTO void streamWriteU16(void *, unsigned short);
FE10_PROTO void streamWriteU32Be(void *, unsigned int);
FE10_PROTO void streamWriteBytes(char *, int, void *);
#else
M2C_UNK streamWriteU8();
M2C_UNK streamWriteU16();
M2C_UNK streamWriteU32Be();
M2C_UNK streamWriteBytes();
#endif

void settingsWriteToStream(
#if TARGET_PC
s8 *arg0, s8 *arg1
#else
s8 *arg0, s32 arg1
#endif
) {
#if TARGET_PC   /* big-endian in the save (fe10/saveio.h) */
    fe10_save_raw(arg1, 8, arg0, "4");
#else
    streamWriteBytes(arg1, 8, arg0);
#endif
    streamWriteU8(arg1, M2C_FIELD(arg0, u8 *, 8));
    streamWriteU8(arg1, M2C_FIELD(arg0, u8 *, 9));
    streamWriteU8(arg1, M2C_FIELD(arg0, u8 *, 0xA));
    streamWriteU8(arg1, M2C_FIELD(arg0, u8 *, 0xB));
    streamWriteU8(arg1, M2C_FIELD(arg0, u8 *, 0xC));
    streamWriteU8(arg1, M2C_FIELD(arg0, u8 *, 0xD));
    streamWriteU8(arg1, M2C_FIELD(arg0, u8 *, 0xE));
    streamWriteU8(arg1, M2C_FIELD(arg0, u8 *, 0xF));
    streamWriteU8(arg1, M2C_FIELD(arg0, u8 *, 0x10));
    streamWriteU8(arg1, M2C_FIELD(arg0, u8 *, 0x11));
    streamWriteU16(arg1, M2C_FIELD(arg0, u16 *, 0x12));
    streamWriteU32Be(arg1, M2C_FIELD(arg0, s32 *, 0x14));
    streamWriteU32Be(arg1, M2C_FIELD(arg0, s32 *, 0x18));
    streamWriteU32Be(arg1, M2C_FIELD(arg0, s32 *, 0x1C));
}
