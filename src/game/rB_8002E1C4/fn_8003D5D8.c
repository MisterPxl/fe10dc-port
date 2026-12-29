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
extern u8 lbl_804CB188[8];
extern u8 lbl_80379728[];
int unitMagicReach(MapUnit* u);
int magicRangeClampedWide(MapUnit* u);
void unitWarpRangeMark(void* a, u8 b);
void moveLimitViewStart(void);
void spriteCreateActive(void* a, void* b);
void adjacentScanHostileNonBoss(MapUnit* u);

void warpRangeShowForTarget(void* a)
{
#if TARGET_PC   /* only a campaign has a staff that warps: at least 5 tiles, as in the GBA games. The game's least is 3 */
    int far = (u8)unitMagicReach(lbl_803CA870.unit);
    unitWarpRangeMark(fe10_p32(lbl_803CA870.x4), far < 5 ? 5 : far);
#else
    unitWarpRangeMark((void*)lbl_803CA870.x4, unitMagicReach(lbl_803CA870.unit));
#endif
    moveLimitViewStart();
    spriteCreateActive(lbl_80379728, a);
}

void warpRangeShowForSelf(void* a)
{
    unitWarpRangeMark(lbl_803CA870.unit, magicRangeClampedWide(lbl_803CA870.unit));
    moveLimitViewStart();
    spriteCreateActive(lbl_80379728, a);
}

void actionEnterAdjacentHostileNonBossSelect(void* a)
{
    adjacentScanHostileNonBoss(lbl_803CA870.unit);
    cursorProcSpawn(lbl_804CB188, a);
}
