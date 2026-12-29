#include "game/names.h"
#include "game/auto/m2c_prelude.h"
extern u8 lbl_8037F7E0[0x10];
extern u8 lbl_8037F7F0[0x10];
extern u8 lbl_803CAB38[0x988];

void tutorialMenuTablesStaticInit(void) {
#if TARGET_PC
    M2C_FIELD(lbl_803CAB38, u32 *, 0xD8) = fe10_c32((const void*)(lbl_8037F7E0));
#else
    M2C_FIELD(lbl_803CAB38, M2C_UNK **, 0xD8) = lbl_8037F7E0;
#endif
#if TARGET_PC
    M2C_FIELD(lbl_803CAB38, u32 *, 0xEC) = fe10_c32((const void*)(lbl_8037F7E0));
#else
    M2C_FIELD(lbl_803CAB38, M2C_UNK **, 0xEC) = lbl_8037F7E0;
#endif
#if TARGET_PC
    M2C_FIELD(lbl_803CAB38, u32 *, 0x100) = fe10_c32((const void*)(lbl_8037F7F0));
#else
    M2C_FIELD(lbl_803CAB38, M2C_UNK **, 0x100) = lbl_8037F7F0;
#endif
}
