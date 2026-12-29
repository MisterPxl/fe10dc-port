#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void battleInitDuelFromTemplates(void *, void *, void *);
FE10_PROTO void weaponSlotSetAndDispatch(void *, char);
FE10_PROTO void battleStaffExpAward(void *);
FE10_PROTO void warpEffectProcSpawn(char, char, void *);
FE10_PROTO void mapUnitsAndFogRefresh(void *);
FE10_PROTO void unitSetTilePosition(void *, char, char);
#else
M2C_UNK battleInitDuelFromTemplates();
M2C_UNK weaponSlotSetAndDispatch();
M2C_UNK battleStaffExpAward();
M2C_UNK warpEffectProcSpawn();
M2C_UNK mapUnitsAndFogRefresh();
M2C_UNK unitSetTilePosition();
#endif
extern u8 lbl_803C8E80[0x1648];
struct S870 { s32 a; s32 b; u8 pad[6]; u8 c; u8 pad1[4]; s8 d; s8 e; u8 pad2[0x11a]; };
extern struct S870 lbl_803CA870;
extern u8 lbl_803EC898[0x15867];

s32 procWarpSeqPlaceUnit(s32 arg0) {
#if TARGET_PC
    unitSetTilePosition(fe10_i2p(lbl_803CA870.b), lbl_803CA870.d, (s8) M2C_FIELD(&lbl_803CA870, u8 *, 0x14));
#else
    unitSetTilePosition(lbl_803CA870.b, lbl_803CA870.d, (s8) M2C_FIELD(&lbl_803CA870, u8 *, 0x14));
#endif
    mapUnitsAndFogRefresh(lbl_803EC898);
#if TARGET_PC
    battleInitDuelFromTemplates(lbl_803C8E80, fe10_i2p(lbl_803CA870.a), fe10_i2p(lbl_803CA870.b));
#else
    battleInitDuelFromTemplates(lbl_803C8E80, lbl_803CA870.a, lbl_803CA870.b);
#endif
    weaponSlotSetAndDispatch(lbl_803C8E80, (s8) lbl_803CA870.c);
    battleStaffExpAward(lbl_803C8E80);
#if TARGET_PC
    warpEffectProcSpawn(lbl_803CA870.d, lbl_803CA870.e, fe10_i2p(arg0));
#else
    warpEffectProcSpawn(lbl_803CA870.d, lbl_803CA870.e, arg0);
#endif
    return 0;
}

