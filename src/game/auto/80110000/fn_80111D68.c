#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void streamWriteU8(char *, char);
FE10_PROTO void streamWriteU16(void *, unsigned short);
FE10_PROTO void streamWriteU32Be(void *, unsigned int);
FE10_PROTO void streamWriteString(char *, char *);
#else
M2C_UNK streamWriteU8();
M2C_UNK streamWriteU16();
M2C_UNK streamWriteU32Be();
M2C_UNK streamWriteString();
#endif

void itemSlotWriteToSave(
#if TARGET_PC
s8 *arg0, s8 *arg1
#else
s8 *arg0, s32 arg1
#endif
) {
    s8 *temp_r5;

#if TARGET_PC
    temp_r5 = ((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0)));
#else
    temp_r5 = M2C_FIELD(arg0, s8 **, 0);
#endif
    if (temp_r5 == NULL) {
        streamWriteU32Be(arg1, 0);
        return;
    }
    streamWriteU16(arg1, M2C_FIELD(temp_r5, u16 *, 0xE));
#if TARGET_PC   /* uses (+4) and flags (+5) are two bytes: big-endian u16 in the save */
    streamWriteU16(arg1, (u16) ((M2C_FIELD(arg0, u8 *, 4) << 8) | M2C_FIELD(arg0, u8 *, 5)));
#else
    streamWriteU16(arg1, M2C_FIELD(arg0, u16 *, 4));
#endif
    if (((u8) M2C_FIELD(arg0, u8 *, 5) >> 5U) & 1) {
        streamWriteString(arg1, arg0 + 6);
        streamWriteU8(arg1, M2C_FIELD(arg0, u8 *, 0x1E));
        streamWriteU8(arg1, M2C_FIELD(arg0, u8 *, 0x1F));
        streamWriteU8(arg1, M2C_FIELD(arg0, u8 *, 0x20));
        streamWriteU8(arg1, M2C_FIELD(arg0, u8 *, 0x21));
        streamWriteU8(arg1, M2C_FIELD(arg0, u8 *, 0x22));
        streamWriteU8(arg1, M2C_FIELD(arg0, u8 *, 0x23));
        streamWriteU8(arg1, M2C_FIELD(arg0, u8 *, 0x24));
        streamWriteU8(arg1, M2C_FIELD(arg0, u8 *, 0x25));
    }
}
