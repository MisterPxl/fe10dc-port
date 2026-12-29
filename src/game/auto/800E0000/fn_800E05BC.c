#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void unitMapPositionRefresh(void *);
FE10_PROTO void mapUnitsAndFogRefresh(void *);
FE10_PROTO void unitLinkCarryPair(void *, void *);
#else
M2C_UNK unitMapPositionRefresh();
M2C_UNK mapUnitsAndFogRefresh();
M2C_UNK unitLinkCarryPair();
#endif
extern u8 lbl_803EC898[0x15867];

void unitRescuePostDestroy(s8 *arg0) {
    s32 temp_r31;

    temp_r31 = M2C_FIELD(arg0, s32 *, 0x58);
#if TARGET_PC
    unitLinkCarryPair(fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0x54)), fe10_i2p(temp_r31));
#else
    unitLinkCarryPair(M2C_FIELD(arg0, s32 *, 0x54), temp_r31);
#endif
#if TARGET_PC
    unitMapPositionRefresh(fe10_i2p(temp_r31));
#else
    unitMapPositionRefresh(temp_r31);
#endif
    mapUnitsAndFogRefresh(lbl_803EC898);
}
