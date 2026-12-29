#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void eventListEnd(unsigned char *);
#else
M2C_UNK eventListEnd();
#endif
#if TARGET_PC
FE10_PROTO void battleInitDuelFromTemplates(void *, void *, void *);
FE10_PROTO void battleSequenceRunCommand(void *, int, int);
FE10_PROTO void battleUnitWeaponSlotSetAndClear(void *, char);
FE10_PROTO void battleExpAwardForUnit(void *);
FE10_PROTO void battleTransformGaugeAdvanceBoth(void *);
FE10_PROTO void * spriteCreateActive(void *, void *);
#else
M2C_UNK battleInitDuelFromTemplates();
M2C_UNK battleSequenceRunCommand();
M2C_UNK battleUnitWeaponSlotSetAndClear();
M2C_UNK battleExpAwardForUnit();
M2C_UNK battleTransformGaugeAdvanceBoth();
M2C_UNK spriteCreateActive();
#endif
extern u8 lbl_8037AF80[0xd8];
extern u8 lbl_803C8E80[0x1648];
extern u8 lbl_803CA870[0x130];

void battleSetupWeaponSlotAndRun(s32 arg0, s32 arg1) {
#if TARGET_PC
    battleInitDuelFromTemplates(lbl_803C8E80, fe10_p32((u32)M2C_FIELD(lbl_803CA870, s32 *, 0)), fe10_p32((u32)M2C_FIELD(lbl_803CA870, s32 *, 4)));
#else
    battleInitDuelFromTemplates(lbl_803C8E80, M2C_FIELD(lbl_803CA870, s32 *, 0), M2C_FIELD(lbl_803CA870, s32 *, 4));
#endif
    battleUnitWeaponSlotSetAndClear(lbl_803C8E80, (s8) M2C_FIELD(lbl_803CA870, u8 *, 0xE));
    battleSequenceRunCommand(lbl_803C8E80, 0xF, 0);
    battleExpAwardForUnit(lbl_803C8E80);
    battleTransformGaugeAdvanceBoth(lbl_803C8E80);
    eventListEnd(lbl_803C8E80 + 0xDE0);
#if TARGET_PC
    spriteCreateActive(lbl_8037AF80, fe10_i2p(arg1));
#else
    spriteCreateActive(lbl_8037AF80, arg1);
#endif
}

