#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * gameDataSettingsPtr(void *);
FE10_PROTO void optionsDefaultsFromSound(void *);
FE10_PROTO void optionsApplyAll(void *);
#else
M2C_UNK gameDataSettingsPtr();
M2C_UNK optionsDefaultsFromSound(M2C_UNK);
M2C_UNK optionsApplyAll(M2C_UNK);
#endif
M2C_UNK fileMenuRememberedRowClear();
extern u8 lbl_803CAB38[0x988];

void gameControllerOptionsFromSound(void) {
    optionsDefaultsFromSound(gameDataSettingsPtr(lbl_803CAB38));
    optionsApplyAll(gameDataSettingsPtr(lbl_803CAB38));
    fileMenuRememberedRowClear();
}
