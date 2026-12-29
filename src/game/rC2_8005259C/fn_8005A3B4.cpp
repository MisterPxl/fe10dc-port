#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

#if TARGET_PC
typedef struct Obj4CB {
    u8 pad0[0x4c];
    FE10_P32(void) p4c;
} Obj4CB;
#else
typedef struct Obj4CB {
    u8 pad0[0x4c];
    void* p4c;
} Obj4CB;
#endif
extern "C" void prepProcStep3(Obj4CB* p) {
    void* q;
    void* r;
    deadCountHide(ctrlInfoStripHideNow(infoPanelsFadeIn()));
    q = p->p4c;
    nodeSetFrameHook(q, prepSortieTilesDrawHook);
    procScriptGotoState(q, 1);
    r = rectNodeFindByName(lbl_80361F9C + 0x15);
    if (r) {
        rectFadeOut(r, 4);
    }
}
