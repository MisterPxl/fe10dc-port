#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void bgmStopByChapterName(int);
FE10_PROTO void soundBgmSlotMute(int, float);
#else
M2C_UNK bgmStopByChapterName();
M2C_UNK soundBgmSlotMute();
#endif
extern f32 lbl_804CD258;

void tutEventProcStep(void) {
    bgmStopByChapterName(0x12C);
    soundBgmSlotMute(1, lbl_804CD258);
    soundBgmSlotMute(2, lbl_804CD258);
}
