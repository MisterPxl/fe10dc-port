#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void sceneryRootReleaseOrSpawn(void *, void *);
FE10_PROTO void nodeTableDestroyByScript(void *);
#else
M2C_UNK sceneryRootReleaseOrSpawn();
M2C_UNK nodeTableDestroyByScript();
#endif
M2C_UNK tutorialEffectsReset();
extern u8 lbl_80381BF0[0x2c];
extern u8 lbl_803CAB38[0x988];

#if TARGET_PC
void tutorialEventEndReleaseMap(s8 *arg0) /* host: the running Proc* (process-script callback) */
#else
void tutorialEventEndReleaseMap(s32 arg0)
#endif
{
    tutorialEffectsReset();
    nodeTableDestroyByScript(lbl_80381BF0);
    sceneryRootReleaseOrSpawn(lbl_803CAB38, arg0);
}
