#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

/* lbl_804CB700 is read twice before either test, so the CSE-defeating volatile access is required to match. */
#define VF (*(volatile u32*)&lbl_804CB700)
extern "C" void mapCursorStepIfWindowActive(void) {
    if (mapVisualizeIsUnheld()) {
        u32 a = VF;
        int t = 0;
        u32 b = VF;
        if ((a & 0x10) && !(b & 0x20)) {
            t = 1;
        }
        if (!t) {
            mapCursorUpdate();
        }
        mapCursorAnimateAndPlace();
    }
}

extern "C" void mapCursorUpdateIfActive(void) {
    if (mapVisualizeIsUnheld()) {
        mapCursorUpdate();
        mapCursorAnimateAndPlace();
    }
}
