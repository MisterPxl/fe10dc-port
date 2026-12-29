#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void forceFadeStart(int, int);
#else
M2C_UNK forceFadeStart();
#endif
u16 forceFadeGetState();
#if TARGET_PC
FE10_PROTO void soundEnvVolumeRamp(char, float, float);
FE10_PROTO void soundSfxVolumeRamp(char, float, float);
FE10_PROTO void soundVoiceVolumeRamp(char, float, float);
#else
M2C_UNK soundEnvVolumeRamp();
M2C_UNK soundSfxVolumeRamp();
M2C_UNK soundVoiceVolumeRamp();
#endif
extern f32 lbl_804CD240;
extern f32 lbl_804CD244;

void eventSkipStartFade(void) {
    if (forceFadeGetState() != 6) {
        forceFadeStart(3, 0x85);
    }
    soundEnvVolumeRamp(1, lbl_804CD240, lbl_804CD244);
    soundSfxVolumeRamp(1, lbl_804CD240, lbl_804CD244);
    soundVoiceVolumeRamp(1, lbl_804CD240, lbl_804CD244);
}
