#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void * procFindByScript(void *);
FE10_PROTO void procHoldCountInc(void *);
FE10_PROTO void * rectNodeFindByName(char *);
#else
s8 * procFindByScript();
M2C_UNK procHoldCountInc(M2C_UNK);
M2C_UNK rectNodeFindByName();
#endif
M2C_UNK uiWindowsDrawLockInc();
M2C_UNK outfitModelStash();
#if TARGET_PC
FE10_PROTO void soundEnvVolumeRamp(char, float, float);
#else
M2C_UNK soundEnvVolumeRamp();
#endif
extern u8 lbl_8038B160[0x508];
extern f32 lbl_804CF798;
extern f32 lbl_804CF7A4;

void basesMenuHideStashModel(void) {
    s8 *temp_r3;

    temp_r3 = procFindByScript(lbl_8038B160);
    if (temp_r3 != NULL) {
        outfitModelStash();
        if (M2C_FIELD(temp_r3, s32 *, 0x40) != 0) {
#if TARGET_PC
            procHoldCountInc(rectNodeFindByName(fe10_p32((u32)M2C_FIELD(temp_r3, s32 *, 0x40))));
#else
            procHoldCountInc(rectNodeFindByName(M2C_FIELD(temp_r3, s32 *, 0x40)));
#endif
        }
        uiWindowsDrawLockInc();
    }
    soundEnvVolumeRamp(6, lbl_804CF798, lbl_804CF7A4);
}

