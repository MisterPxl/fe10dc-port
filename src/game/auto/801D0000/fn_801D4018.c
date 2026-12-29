#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void mapLoadChapterData(char *, char *);
#else
M2C_UNK mapLoadChapterData();
#endif
extern u8 lbl_803CAB38[0x988];

void basesMapLoad(void) {
    mapLoadChapterData(lbl_803CAB38, lbl_803CAB38 + 0x914);
}
