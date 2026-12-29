#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void battleResultsWriteBack(void *);
FE10_PROTO char * battleDownedCombatant(char *);
FE10_PROTO char * battleUnitForFlaggedSide(char *);
FE10_PROTO void nodeDestroy(void *);
FE10_PROTO int unitTurnTowardUnit(void *, void *, int, int, void *);
FE10_PROTO int unitCanJoinParty(void *);
#else
M2C_UNK battleResultsWriteBack();
s8 * battleDownedCombatant();
s8 * battleUnitForFlaggedSide();
M2C_UNK nodeDestroy();
M2C_UNK unitTurnTowardUnit();
s32 unitCanJoinParty();
#endif
M2C_UNK mapViewSettingsLoadFromBuffer();
#if TARGET_PC
FE10_PROTO void procCcActorSpawn(void *, void *);
#else
M2C_UNK procCcActorSpawn();
#endif
extern u8 lbl_803C8E80[0x1648];

void mapBattleExitApplyResult(
#if TARGET_PC
void *arg0
#else
s32 arg0
#endif
) {
    u32 *temp_r3;
    s32 temp_r31;
    s32 temp_r30_2;
    u32 temp_r30_3;
    s32 *temp_r3_2;
    u16 *temp_r30;

    battleResultsWriteBack(lbl_803C8E80);
    temp_r3 = battleDownedCombatant(lbl_803C8E80);
    if (temp_r3 != NULL) {
#if TARGET_PC
        temp_r30 = ((u16 *)fe10_p32(M2C_FIELD(temp_r3, u32 *, 0x3F0)));
#else
        temp_r30 = M2C_FIELD(temp_r3, u16 **, 0x3F0);
#endif
        if ((temp_r30 != NULL) && (unitCanJoinParty(temp_r30) == 0)) {
            *temp_r30 |= 0x10;
        }
    }
    temp_r31 = M2C_FIELD(lbl_803C8E80, s32 *, 0x3F0);
    temp_r30_2 = M2C_FIELD(lbl_803C8E80, s32 *, 0x890);
    if ((temp_r31 != 0) && (temp_r30_2 != 0)) {
#if TARGET_PC
        unitTurnTowardUnit(fe10_i2p(temp_r31), fe10_i2p(temp_r30_2), 0, 0, 0);
#else
        unitTurnTowardUnit(temp_r31, temp_r30_2, 0, 0, 0);
#endif
#if TARGET_PC
        unitTurnTowardUnit(fe10_i2p(temp_r30_2), fe10_i2p(temp_r31), 0, 0, 0);
#else
        unitTurnTowardUnit(temp_r30_2, temp_r31, 0, 0, 0);
#endif
    }
    temp_r3_2 = battleUnitForFlaggedSide(lbl_803C8E80);
    if (temp_r3_2 != NULL) {
        temp_r30_3 = M2C_FIELD(temp_r3_2, s32 *, 0x3F0);
        if (temp_r30_3 != 0) {
            mapViewSettingsLoadFromBuffer();
#if TARGET_PC
            procCcActorSpawn(fe10_i2p(temp_r30_3), arg0);
#else
            procCcActorSpawn(temp_r30_3, arg0);
#endif
        }
    }
    if (M2C_FIELD(lbl_803C8E80, s32 *, 0x15EC) & 0x200000) {
        nodeDestroy(arg0);
    }
}
