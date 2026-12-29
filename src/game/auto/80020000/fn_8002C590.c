#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO int unitHpIsZero(void *);
#else
s32 unitHpIsZero();
#endif

s8 *battleDownedCombatant(s8 *arg0) {
    s32 temp_r4;

    if (((s32) M2C_FIELD(arg0, s32 *, 0xEC) == 0) && ((s32) M2C_FIELD(arg0, s32 *, 0x58C) == 0)) {
        return NULL;
    }
    temp_r4 = M2C_FIELD(arg0, s32 *, 0x15EC);
    if (temp_r4 & 0x100) {
        return NULL;
    }
    if (temp_r4 & 1) {
        if (unitHpIsZero(arg0) != 0) {
            return arg0;
        }
        return NULL;
    }
    if (unitHpIsZero(arg0 + 0x4A0) != 0) {
        return arg0 + 0x4A0;
    }
    if (unitHpIsZero(arg0) != 0) {
        return arg0;
    }
    return NULL;
}
