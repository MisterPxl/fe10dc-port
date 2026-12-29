#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void gameDataBonusExpSet(void *, float, ...);
FE10_PROTO void * chapterDataFind(int);
#else
M2C_UNK gameDataBonusExpSet();
s8 * chapterDataFind();
#endif

void gameDataBonusExpAdd(s8 *arg0, f32 farg0) {
    f32 temp_f2;
    u8 temp_r0;

    temp_r0 = M2C_FIELD(chapterDataFind(M2C_FIELD(arg0, u8 *, 0x10)), u8 *, 0x89);
    switch ((s32) temp_r0) {                        /* irregular */
    case 0:
        gameDataBonusExpSet(arg0, M2C_FIELD(arg0, f32 *, 0x24) + farg0);
        return;
    case 1:
        gameDataBonusExpSet(arg0, M2C_FIELD(arg0, f32 *, 0x28) + farg0);
        return;
    case 2:
        gameDataBonusExpSet(arg0, M2C_FIELD(arg0, f32 *, 0x2C) + farg0);
        return;
    case 3:
        gameDataBonusExpSet(arg0, farg0 + (M2C_FIELD(arg0, f32 *, 0x28) + M2C_FIELD(arg0, f32 *, 0x2C)));
        return;
    case 4:
        temp_f2 = M2C_FIELD(arg0, f32 *, 0x24);
        gameDataBonusExpSet(arg0, farg0 + (M2C_FIELD(arg0, f32 *, 0x2C) + (temp_f2 + M2C_FIELD(arg0, f32 *, 0x28))), temp_f2);
        return;
    }
}
