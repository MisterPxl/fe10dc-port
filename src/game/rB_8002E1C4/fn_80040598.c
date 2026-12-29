#include "game/names.h"
#include "game/rB_8002E1C4/types.h"

typedef struct MapUnit MapUnit;
#if TARGET_PC   /* Wii layout (CmdState lbl_803CA870) */
typedef struct RangeState { FE10_P32(MapUnit) unit; u32 x4; u8 pad[0x130 - 8]; } RangeState;
#else
typedef struct RangeState { MapUnit* unit; u32 x4; u8 pad[0x130 - 8]; } RangeState;
#endif
extern RangeState lbl_803CA870;
void unitEquippedWeaponSlot(MapUnit* u);

void activeUnitEquippedWeaponSlot(void)
{
    unitEquippedWeaponSlot(lbl_803CA870.unit);
}
