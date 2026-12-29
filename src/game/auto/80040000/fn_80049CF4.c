#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO int eventHasType(unsigned char *, unsigned int);
#else
s32 eventHasType();
#endif
#if TARGET_PC
FE10_PROTO void unitStatusHeaderReset(void *, void *, int);
#else
M2C_UNK unitStatusHeaderReset();
#endif
extern u8 lbl_803C8E80[0x1648];

void battleEvilEyeHitStatusReset(void) {
    if (eventHasType(lbl_803C8E80 + 0xDE0, 0x6E) != 0) {
        unitStatusHeaderReset(lbl_803C8E80 + 0x5B0, lbl_803C8E80 + 0x4A0, 1);
#if TARGET_PC
        unitStatusHeaderReset(((s8 *)fe10_p32(M2C_FIELD(lbl_803C8E80, u32 *, 0x890))) + 0x110, ((s8 *)fe10_p32(M2C_FIELD(lbl_803C8E80, u32 *, 0x890))), 1);
#else
        unitStatusHeaderReset(M2C_FIELD(lbl_803C8E80, s8 **, 0x890) + 0x110, M2C_FIELD(lbl_803C8E80, s8 **, 0x890), 1);
#endif
    }
}
