#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void * gameDataCurrentChapterRecord(void *);
FE10_PROTO char * soundMapBgmSlotFind(char **, int);
FE10_PROTO void soundBgmStopByName(char *, float);
#else
s32 gameDataCurrentChapterRecord();
s32 soundMapBgmSlotFind();
M2C_UNK soundBgmStopByName();
#endif
extern u8 lbl_803CAB38[0x988];

void bgmStopByChapterName(s32 arg0) {
    soundBgmStopByName(soundMapBgmSlotFind(gameDataCurrentChapterRecord(lbl_803CAB38), M2C_FIELD(lbl_803CAB38, u8 *, 0x11)), (f32) arg0);
}
