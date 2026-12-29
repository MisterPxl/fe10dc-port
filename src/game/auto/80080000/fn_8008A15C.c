#include "game/names.h"
#include "game/auto/m2c_prelude.h"
M2C_UNK resetSequenceBegin();
s32 saveWorkerIsIdle();
extern s16 lbl_804CA3C8;
extern s32 lbl_804CB700;

void resetSequencePollAndRun(void) {
    if ((saveWorkerIsIdle() != 0) && !(lbl_804CB700 & 0x100) && ((s16) lbl_804CA3C8 >= 0)) {
        resetSequenceBegin();
    }
}
