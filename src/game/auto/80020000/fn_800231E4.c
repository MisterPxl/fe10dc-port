#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void armyListInit(char *, char);
FE10_PROTO void armyListAddBack(void *, void *);
FE10_PROTO void armyListRemove(void *, void *);
#else
M2C_UNK armyListInit();
M2C_UNK armyListAddBack();
M2C_UNK armyListRemove();
#endif
extern s8 *lbl_804CB814;

void reinforceChosenUnitsFirst(void) {
#if TARGET_PC
    u32 sp8[3];   /* unit list head: first, last, side (12 bytes) */
#else
    s8 *sp8;
#endif
    s8 *temp_r31;
    s8 *temp_r31_2;
    s8 *temp_r31_3;
    s8 *var_r30;
    s8 *var_r30_2;
    s8 *var_r30_3;

    armyListInit(&sp8, 5);
#if TARGET_PC
    var_r30 = ((s8 *)fe10_p32(M2C_FIELD(lbl_804CB814, u32 *, 0x3C)));
#else
    var_r30 = M2C_FIELD(lbl_804CB814, s8 **, 0x3C);
#endif
    goto loop_4;
block_1:
#if TARGET_PC
    temp_r31 = ((s8 *)fe10_p32(M2C_FIELD(var_r30, u32 *, 0xE8)));
#else
    temp_r31 = M2C_FIELD(var_r30, s8 **, 0xE8);
#endif
    if (!(M2C_FIELD(var_r30, s32 *, 0x10C) & 0x400000)) {
        goto block_3;
    }
#if TARGET_PC
    armyListRemove(fe10_p32((u32)M2C_FIELD(var_r30, s32 *, 0xF4)), var_r30);
#else
    armyListRemove(M2C_FIELD(var_r30, s32 *, 0xF4), var_r30);
#endif
    armyListAddBack(&sp8, var_r30);
block_3:
    var_r30 = temp_r31;
loop_4:
    if (var_r30 != NULL) {
        goto block_1;
    }
#if TARGET_PC
    var_r30_2 = ((s8 *)fe10_p32(M2C_FIELD(lbl_804CB814, u32 *, 0x3C)));
#else
    var_r30_2 = M2C_FIELD(lbl_804CB814, s8 **, 0x3C);
#endif
    goto loop_8;
block_6:
#if TARGET_PC
    temp_r31_2 = ((s8 *)fe10_p32(M2C_FIELD(var_r30_2, u32 *, 0xE8)));
#else
    temp_r31_2 = M2C_FIELD(var_r30_2, s8 **, 0xE8);
#endif
    if (M2C_FIELD(var_r30_2, s32 *, 0x10C) & 0x400000) {
        goto block_9;
    }
#if TARGET_PC
    armyListRemove(fe10_p32((u32)M2C_FIELD(var_r30_2, s32 *, 0xF4)), var_r30_2);
#else
    armyListRemove(M2C_FIELD(var_r30_2, s32 *, 0xF4), var_r30_2);
#endif
    armyListAddBack(&sp8, var_r30_2);
    var_r30_2 = temp_r31_2;
loop_8:
    if (var_r30_2 != NULL) {
        goto block_6;
    }
block_9:
#if TARGET_PC
    var_r30_3 = ((s8 *)fe10_p32(sp8[0]));
#else
    var_r30_3 = sp8;
#endif
    goto loop_11;
block_10:
#if TARGET_PC
    temp_r31_3 = ((s8 *)fe10_p32(M2C_FIELD(var_r30_3, u32 *, 0xE8)));
#else
    temp_r31_3 = M2C_FIELD(var_r30_3, s8 **, 0xE8);
#endif
#if TARGET_PC
    armyListRemove(fe10_p32((u32)M2C_FIELD(var_r30_3, s32 *, 0xF4)), var_r30_3);
#else
    armyListRemove(M2C_FIELD(var_r30_3, s32 *, 0xF4), var_r30_3);
#endif
    armyListAddBack(lbl_804CB814 + 0x3C, var_r30_3);
    var_r30_3 = temp_r31_3;
loop_11:
    if (var_r30_3 != NULL) {
        goto block_10;
    }
    return;
}
