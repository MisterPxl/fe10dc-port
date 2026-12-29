#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
void gActorSetAlpha(void*, int);
#if TARGET_PC
FE10_PROTO void * sceneryRootGet(void);
FE10_PROTO void sceneryRefreshTerrainAfterChange(void *, int);
#else
int sceneryRootGet(void);
void sceneryRefreshTerrainAfterChange(int, int);
#endif
void unitsRefreshMapPositionsActiveArmies(void);
void sceneryEntryOpenInstant(u8 *arg0, s32 arg1) {
    *arg0 |= 0xC;
    gActorSetAlpha(arg0 + 0x14, 0);
    if (arg1 != 0) {
        sceneryRefreshTerrainAfterChange(sceneryRootGet(), 1);
        unitsRefreshMapPositionsActiveArmies();
    }
}
