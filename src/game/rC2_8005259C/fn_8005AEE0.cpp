#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" void prepProcStep4(void) {
    unitInfoFadeIn();
    mapUnitsAndFogRefresh(lbl_803EC898);
    procMapSightChangedSpawn(0);
}

extern "C" void prepProcStep5(Obj4CB2* p) {
    void* q;
    void* r;
    while (lbl_804CB818) {
        cameraUnlock();
    }
    deadCountHide(ctrlInfoStripHideNow(infoPanelsFadeIn()));
    q = p->p4c;
    nodeSetFrameHook(q, 0);
    procScriptGotoState(q, 0);
    r = rectNodeFindByName(lbl_80361F9C + 0x15);
    if (r) {
        rectFadeOut(r, 4);
    }
}
