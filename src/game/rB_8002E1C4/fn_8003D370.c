#include "game/names.h"
#include "game/rB_8002E1C4/types.h"

typedef struct MapUnit MapUnit;
#if TARGET_PC   /* Wii layout (CmdState lbl_803CA870) */
typedef struct RangeState { FE10_P32(MapUnit) unit; u32 x4; u8 pad[0x130 - 8]; } RangeState;
#else
typedef struct RangeState { MapUnit* unit; u32 x4; u8 pad[0x130 - 8]; } RangeState;
#endif
extern RangeState lbl_803CA870; /* current map-range state */
void cursorProcSpawn(void* a, void* b);
extern u8 lbl_804CB190[8];
void adjacentScanFriendlyTarget(MapUnit* u);

void actionEnterAdjacentFriendlyPlain(void* a)
{
    adjacentScanFriendlyTarget(lbl_803CA870.unit);
    cursorProcSpawn(lbl_804CB190, a);
}

extern u8 lbl_804CB188[8];
void** selectedItemSlotAddress(RangeState* s);
void reachScanHitRate(MapUnit* u, void* target);

void actionEnterRescueStaffTargets(void* a)
{
#if TARGET_PC   /* the item slot's data pointer is a 32-bit word */
    reachScanHitRate(lbl_803CA870.unit, fe10_p32(*(u32*)selectedItemSlotAddress(&lbl_803CA870)));
#else
    reachScanHitRate(lbl_803CA870.unit, *selectedItemSlotAddress(&lbl_803CA870));
#endif
    cursorProcSpawn(lbl_804CB188, a);
}
