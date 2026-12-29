#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO int gameDataChapterNamePrefixCheckA(void *);
#else
s32 gameDataChapterNamePrefixCheckA();
#endif
extern u8 lbl_803CAB38[0x988];

s32 baseMenuRowStateEditSkill(void) {
    s32 temp_r3;

    temp_r3 = gameDataChapterNamePrefixCheckA(lbl_803CAB38);
    return ((s32) (-temp_r3 | temp_r3) >> 0x1F) & 2;
}
