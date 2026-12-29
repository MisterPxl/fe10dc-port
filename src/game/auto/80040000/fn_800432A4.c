#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void mapCursorSetTilePos(void *, float, float);
#else
M2C_UNK mapCursorSetTilePos();
#endif
s8 * armyFindHeroUnit(s32);
extern u8 lbl_803CAB38[0x988];

void cursorMoveToArmyHero(void) {
    s8 *temp_r3;

    temp_r3 = armyFindHeroUnit(M2C_FIELD(lbl_803CAB38, u8 *, 0x11));
    if ((temp_r3 != NULL) && !(M2C_FIELD(temp_r3, s32 *, 0x10C) & 0x010000DC)) {
        mapCursorSetTilePos(lbl_803CAB38, (f32) (s8) M2C_FIELD(temp_r3, u8 *, 0x102), (f32) (s8) M2C_FIELD(temp_r3, u8 *, 0x103));
    }
}
