#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * gameDataSettingsPtr(void *);
#else
s8 * gameDataSettingsPtr();
#endif
extern u8 lbl_803CAB38[0x988];

u8 scriptConfigTutGetsfxvol(void) {
    return M2C_FIELD(gameDataSettingsPtr(lbl_803CAB38), u8 *, 0xE);
}
