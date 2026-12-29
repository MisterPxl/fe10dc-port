#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void sceneryRootReleaseOrSpawn(void *, void *);
FE10_PROTO void * procFindByScript(void *);
#else
M2C_UNK sceneryRootReleaseOrSpawn();
s32 procFindByScript();
#endif
M2C_UNK tutorialEffectsReset();
M2C_UNK strcpy();
extern u8 lbl_80381BF0[0x2c];
extern u8 lbl_803CAB38[0x988];

#if TARGET_PC
void tutorialReplayBegin(s8 *arg0) /* host: the running Proc* (process-script callback) */
#else
void tutorialReplayBegin(s32 arg0)
#endif
{
    tutorialEffectsReset();
    strcpy(arg0 + 0x30, procFindByScript(lbl_80381BF0) + 0x30);
    sceneryRootReleaseOrSpawn(lbl_803CAB38, arg0);
}
