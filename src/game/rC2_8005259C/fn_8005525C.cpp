#include "game/names.h"
#include "game/rC2_8005259C/more.h"
#pragma use_lmw_stmw on

extern "C" void blessSlotStep(P6* p) {
    int i = p->h6e++;
    if (!getV(p, i)) {
        procScriptGotoState(p, 0x63);
        return;
    }
    moveSessionStartForUnit(&lbl_803CA870, getV(p, i));
    switch (getB(p, i)) {
    case 1: actionSkyBlessingStart(&lbl_803CA870, p); break;
    case 2: restTargetsScanAndSetup(&lbl_803CA870, p); break;
    }
}
