#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void unitMapPositionRefresh(void *);
FE10_PROTO void mapUnitsAndFogRefresh(void *);
FE10_PROTO void unitSetTilePosition(void *, char, char);
#else
M2C_UNK unitMapPositionRefresh();
M2C_UNK mapUnitsAndFogRefresh();
M2C_UNK unitSetTilePosition();
#endif
extern u8 lbl_803EC898[0x15867];

void moveSessionRestorePosition(s8 *arg0) {
#if TARGET_PC
    unitSetTilePosition(fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0)), (s8) M2C_FIELD(arg0, u8 *, 0xF), (s8) M2C_FIELD(arg0, u8 *, 0x10));
#else
    unitSetTilePosition(M2C_FIELD(arg0, s32 *, 0), (s8) M2C_FIELD(arg0, u8 *, 0xF), (s8) M2C_FIELD(arg0, u8 *, 0x10));
#endif
#if TARGET_PC
    unitMapPositionRefresh(fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0)));
#else
    unitMapPositionRefresh(M2C_FIELD(arg0, s32 *, 0));
#endif
    mapUnitsAndFogRefresh(lbl_803EC898);
}
