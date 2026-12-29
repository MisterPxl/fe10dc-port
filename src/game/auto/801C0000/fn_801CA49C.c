#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
void gActorSetAlpha(void*, int);
#if TARGET_PC
FE10_PROTO void * sceneryRootGet(void);
FE10_PROTO void sceneryRefreshTerrainAfterChange(void *, int);
#else
s32 sceneryRootGet();
void sceneryRefreshTerrainAfterChange(int, int);
#endif
void unitsRefreshMapPositionsActiveArmies(void);
void sceneryEntryCloseInstant(u8 *arg0, s32 arg1) {
#if TARGET_PC   /* host pointer, not an s32 */
    void *t;
#else
    s32 t;
#endif
    *arg0 &= 0xFFFFFFF3;
    gActorSetAlpha(arg0 + 0x14, 0xFF);
    if (arg1 != 0) {
        t = sceneryRootGet();
        if (t != 0) {
            sceneryRefreshTerrainAfterChange(t, 1);
        }
        unitsRefreshMapPositionsActiveArmies();
    }
}
