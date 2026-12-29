#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void fn_8031DD0C(void *);
#else
M2C_UNK fn_8031DD0C();
#endif
extern u8 lbl_80380888[0x18];
extern u8 lbl_803CD828[0x100];

void residentSymbolLockStaticInit(void) {
#if TARGET_PC   /* Wii layout: 32-bit vptr at +0, the OSMutex at +4 */
    M2C_FIELD(lbl_803CD828, u32 *, 0) = fe10_c32(lbl_80380888);
    fn_8031DD0C(lbl_803CD828 + 4);
#else
    M2C_FIELD(lbl_803CD828, u8 **, 0) = lbl_80380888;
    fn_8031DD0C(lbl_803CD828 + 4, lbl_80380888);
#endif
}
