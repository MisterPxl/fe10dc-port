#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void battleInitFromTableWithUnit(void *, void *, char);
FE10_PROTO void weaponSlotSetAndDispatch(void *, char);
FE10_PROTO void battleStaffExpAward(void *);
FE10_PROTO void warpEffectProcSpawn(char, char, void *);
FE10_PROTO void mapUnitsAndFogRefresh(void *);
FE10_PROTO void unitSetTilePosition(void *, char, char);
#else
M2C_UNK battleInitFromTableWithUnit();
M2C_UNK weaponSlotSetAndDispatch();
M2C_UNK battleStaffExpAward();
M2C_UNK warpEffectProcSpawn();
M2C_UNK mapUnitsAndFogRefresh();
M2C_UNK unitSetTilePosition();
#endif
extern u8 lbl_803C8E80[0x1648];
extern u8 lbl_803CA870[0x130];
extern u8 lbl_803EC898[0x15867];

s32 procRewarpSeqPlaceUnit(s32 arg0) {
    s32 a;
    s32 b;
#if TARGET_PC
    unitSetTilePosition(fe10_p32((u32)M2C_FIELD(lbl_803CA870, s32 *, 0)), (s8) M2C_FIELD(lbl_803CA870, u8 *, 0x13), (s8) M2C_FIELD(lbl_803CA870, u8 *, 0x14));
#else
    unitSetTilePosition(M2C_FIELD(lbl_803CA870, s32 *, 0), (s8) M2C_FIELD(lbl_803CA870, u8 *, 0x13), (s8) M2C_FIELD(lbl_803CA870, u8 *, 0x14));
#endif
    mapUnitsAndFogRefresh(lbl_803EC898);
#if TARGET_PC
    battleInitFromTableWithUnit(lbl_803C8E80, fe10_p32((u32)M2C_FIELD(lbl_803CA870, s32 *, 0)), -1);
#else
    battleInitFromTableWithUnit(lbl_803C8E80, M2C_FIELD(lbl_803CA870, s32 *, 0), -1);
#endif
    weaponSlotSetAndDispatch(lbl_803C8E80, (s8) M2C_FIELD(lbl_803CA870, u8 *, 0xE));
    battleStaffExpAward(lbl_803C8E80);
    a = M2C_FIELD(lbl_803CA870, s8 *, 0x13);
    b = M2C_FIELD(lbl_803CA870, s8 *, 0x14);
#if TARGET_PC
    warpEffectProcSpawn(a, b, fe10_i2p(arg0));
#else
    warpEffectProcSpawn(a, b, arg0);
#endif
    return 0;
}

