#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * gameDataSettingsPtr(void *);
FE10_PROTO void optionsResetDefaults(void *);
FE10_PROTO void optionsApplyAll(void *);
#else
M2C_UNK gameDataSettingsPtr();
M2C_UNK optionsResetDefaults(M2C_UNK);
M2C_UNK optionsApplyAll(M2C_UNK);
#endif
extern u8 lbl_803CAB38[0x988];

void gameCtrlOptionsReset(void) {
    optionsResetDefaults(gameDataSettingsPtr(lbl_803CAB38));
    optionsApplyAll(gameDataSettingsPtr(lbl_803CAB38));
}
