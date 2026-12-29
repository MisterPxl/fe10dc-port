#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void * gameDataCurrentChapterRecord(void *);
FE10_PROTO char * soundMapBgmSlotFind(char **, int);
FE10_PROTO void nodeUnblock(void *);
FE10_PROTO s8 soundBgmFindByName(char *);
#else
M2C_UNK gameDataCurrentChapterRecord();
M2C_UNK soundMapBgmSlotFind();
M2C_UNK nodeUnblock();
s8 soundBgmFindByName(M2C_UNK);
#endif
extern u8 lbl_803CAB38[0x988];

#if TARGET_PC
void bgmWaitStartUnblock(s8 *arg0) /* host: the running Proc* (process-script callback) */
#else
void bgmWaitStartUnblock(s32 arg0)
#endif
{
    s8 temp_r3;

    temp_r3 = soundBgmFindByName(soundMapBgmSlotFind(gameDataCurrentChapterRecord(lbl_803CAB38), M2C_FIELD(lbl_803CAB38, u8 *, 0x11)));
    if ((u32) ((u32) ((-1 - temp_r3) | (temp_r3 + 1)) >> 0x1FU) == 1) {
        nodeUnblock(arg0);
    }
}

