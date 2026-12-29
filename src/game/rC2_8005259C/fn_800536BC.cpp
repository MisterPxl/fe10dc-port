#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" void playerPhaseInfoBarCloseStep(void* p) {
    if (lbl_803CA870.b0c == 0x61) {
        ctrlInfoStripStartHideDelayed();
        nodeDestroy(p);
    }
}
