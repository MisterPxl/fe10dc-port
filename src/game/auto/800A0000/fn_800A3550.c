#include "game/names.h"
#include "game/auto/m2c_prelude.h"
u32 * gameDataSettingsPtr();
extern u8 lbl_803CAB38[0x988];

s32 scriptGetTutorial(void) {
    return (((u32) *gameDataSettingsPtr(lbl_803CAB38) >> 0x11U) & 1) ^ 1;
}
