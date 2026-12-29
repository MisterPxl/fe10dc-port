#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void mapUnitsAndFogRefresh(void *);
FE10_PROTO void unitLinkCarryPair(void *, void *);
#else
M2C_UNK mapUnitsAndFogRefresh();
M2C_UNK unitLinkCarryPair();
#endif
extern u8 lbl_803EC898[0x15867];

void unitChildSendPostDestroy(s8 *arg0) {
#if TARGET_PC
    unitLinkCarryPair(fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0x58)), fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0x5C)));
#else
    unitLinkCarryPair(M2C_FIELD(arg0, s32 *, 0x58), M2C_FIELD(arg0, s32 *, 0x5C));
#endif
    mapUnitsAndFogRefresh(lbl_803EC898);
}
