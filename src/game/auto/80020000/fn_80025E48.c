#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO int gameFlagNameIsSet(char *);
FE10_PROTO void * gameDataSettingsPtr(void *);
#else
s32 gameFlagNameIsSet();
s8 * gameDataSettingsPtr();
#endif
extern u8 lbl_80379324[0xc];
extern u8 lbl_803CAB38[0x988];

s32 menuIsActiveMapTutorial(void) {
    u8 temp_r4;

    if (gameFlagNameIsSet(lbl_80379324) != 0) {
        return 3;
    }
    temp_r4 = M2C_FIELD(gameDataSettingsPtr(lbl_803CAB38), u8 *, 0x11);
    return ((s32) ~((temp_r4 - 2) | (2 - temp_r4)) >> 0x1F) & 3;
}
