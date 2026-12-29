#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO int scriptRegisterCommand(char *, void *, unsigned char);
#else
M2C_UNK scriptRegisterCommand();
#endif
extern u8 scriptAchieveSet[0x110];
extern u8 scriptPlayerDeadCheck[0x14];
extern u8 scriptEnemyDeadCheck[0x14];
extern u8 scriptEnemyUnitCheckByPID[0x74];
extern u8 scriptEnemyMonkCheck[0xac];
extern u8 scriptEnemySelfDefenceCheck[0x78];
extern u8 scriptEnemyTigerCheck[0x78];
extern u8 scriptPlayerEscapeCheck[0x130];
extern u8 scriptPlayerEscapeCount[0x134];
extern u8 scriptShooterBulletCheck[0xa8];
extern u8 scriptGetDiedPlayerCount[0x38];
extern u8 lbl_803631E0[0x110];

void scriptApiRegisterAchieve(void) {
    scriptRegisterCommand(lbl_803631E0 + 0x4D, scriptAchieveSet, 2);
    scriptRegisterCommand(lbl_803631E0 + 0x58, scriptPlayerDeadCheck, 0);
    scriptRegisterCommand(lbl_803631E0 + 0x68, scriptEnemyDeadCheck, 0);
    scriptRegisterCommand(lbl_803631E0 + 0x77, scriptEnemyUnitCheckByPID, 1);
    scriptRegisterCommand(lbl_803631E0 + 0x8B, scriptEnemyMonkCheck, 0);
    scriptRegisterCommand(lbl_803631E0 + 0x9A, scriptEnemySelfDefenceCheck, 0);
    scriptRegisterCommand(lbl_803631E0 + 0xB0, scriptEnemyTigerCheck, 0);
    scriptRegisterCommand(lbl_803631E0 + 0xC0, scriptPlayerEscapeCheck, 0);
    scriptRegisterCommand(lbl_803631E0 + 0xD2, scriptPlayerEscapeCount, 0);
    scriptRegisterCommand(lbl_803631E0 + 0xE4, scriptShooterBulletCheck, 0);
    scriptRegisterCommand(lbl_803631E0 + 0xF7, scriptGetDiedPlayerCount, 0);
}
