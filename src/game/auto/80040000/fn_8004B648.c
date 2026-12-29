#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * gameDataCurrentChapterRecord(void *);
FE10_PROTO char * nameStringBuildSuffix2(void *);
FE10_PROTO char * messageTextResolve(char *);
FE10_PROTO void messageArgSetString(int, char *);
#else
M2C_UNK gameDataCurrentChapterRecord();
s32 nameStringBuildSuffix2(M2C_UNK);
M2C_UNK messageTextResolve();
M2C_UNK messageArgSetString();
#endif
extern u8 lbl_803CAB38[0x988];
extern u8 lbl_804CA150[0x7];

void sideTripAskSlot08CaptionBuild(void) {
    messageArgSetString(0, nameStringBuildSuffix2(gameDataCurrentChapterRecord(lbl_803CAB38)));
    messageTextResolve(lbl_804CA150);
}
