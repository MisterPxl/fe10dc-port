#include "game/names.h"
#include "game/auto/m2c_prelude.h"
s32 * gameDataSettingsPtr();
extern u8 lbl_803CAB38[0x988];

#if TARGET_PC
extern int fe10_everyone_hostile; /* fn_8010DB48.cpp */
#endif
s32 armyRelationById(u32 arg0, u32 arg1) {
#if TARGET_PC
    if (fe10_everyone_hostile) return 1;
#endif
    if (arg0 == arg1) {
        return 0;
    }
    if ((u32) (*gameDataSettingsPtr(lbl_803CAB38) & 3) == 2) {
        return 1;
    }
    if ((arg0 == 1U) || (arg1 == 1U)) {
        return 1;
    }
    return 2;
}
