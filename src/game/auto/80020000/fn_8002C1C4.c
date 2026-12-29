#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void eventPushValue(void *, unsigned int, short);
#else
M2C_UNK eventPushValue();
#endif
M2C_UNK unitExperienceAddWithLevelUp();
#if TARGET_PC
FE10_PROTO unsigned char unitExpUntilLevelCapClamped(void *);
FE10_PROTO u8 unitAdjustExpGain(void *, s32);
FE10_PROTO unsigned char unitGetExperience(void *);
#else
u8 unitExpUntilLevelCapClamped();
u8 unitAdjustExpGain(s32, s32);
u8 unitGetExperience();
#endif

void unitExperienceAward(s32 arg0, s32 arg1) {
    u8 var_r31;

#if TARGET_PC
    var_r31 = unitAdjustExpGain(fe10_i2p(arg0), arg1);
#else
    var_r31 = unitAdjustExpGain(arg0, arg1);
#endif
#if TARGET_PC
    if (var_r31 > unitExpUntilLevelCapClamped(fe10_i2p(arg0)))
#else
    if (var_r31 > unitExpUntilLevelCapClamped(arg0))
#endif
    {
#if TARGET_PC
        var_r31 = unitExpUntilLevelCapClamped(fe10_i2p(arg0));
#else
        var_r31 = unitExpUntilLevelCapClamped(arg0);
#endif
    }
    if (var_r31 != 0) {
#if TARGET_PC
        eventPushValue(fe10_i2p(arg0 + 0xDE0), 0x2B, 0U);
#else
        eventPushValue(arg0 + 0xDE0, 0x2B, 0U);
#endif
#if TARGET_PC
        eventPushValue(fe10_i2p(arg0 + 0xDE0), 0x2D, unitGetExperience(fe10_i2p(arg0)));
#else
        eventPushValue(arg0 + 0xDE0, 0x2D, unitGetExperience(arg0));
#endif
#if TARGET_PC
        eventPushValue(fe10_i2p(arg0 + 0xDE0), 0x2E, var_r31);
#else
        eventPushValue(arg0 + 0xDE0, 0x2E, var_r31);
#endif
        unitExperienceAddWithLevelUp(arg0, var_r31, arg0 + 0xDE0);
    }
}
