#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" void prepProcStep2(Obj4CB2* p) {
    void* q;
    void* r;
    while (lbl_804CB818) {
        cameraUnlock();
    }
    deadCountHide(ctrlInfoStripHideNow(infoPanelsFadeIn()));
    q = p->p4c;
    nodeSetFrameHook(q, prepSortieTilesDrawHook);
    procScriptGotoState(q, 1);
    r = rectNodeFindByName(lbl_80361F9C + 0x15);
    if (r) {
        rectFadeOut(r, 4);
    }
    lbl_803CA870.x11 = -1;
    lbl_803CA870.y12 = -1;
}

extern "C" void prepSortieTilesDrawHook(void* p) {
    if (mapVisualizeIsUnheld()) {
        gCameraRenderCommandAppend(3, sortieTilesDraw, p);
    }
}
