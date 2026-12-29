#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" void actionResultAdvance(void* p) {
    switch (lbl_803CA870.b0c) {
    case 0x33:
    case 0x34:
        procScriptGotoState(p, 8);
        return;
    }
    actionResultApplyByKind(&lbl_803CA870, p);
}

extern "C" void moveSessionCommitThunk(void) {
    moveSessionCommit(&lbl_803CA870, 1);
}

#if TARGET_PC
extern "C" int fe10_rewind_pending(void);   /* port/rvl-extra/rewind.cpp */
#endif
extern "C" void unitMarkActed(void* p) {
    u64 f;
    Unit2* u = (Unit2*)lbl_803CA870.unit;
    f = u->flags108;
    if (!(f & 1)) {
        u->flags108 = f | 1;
#if TARGET_PC
        /* Rewind: the lord fell in this action; without a unit left to act the phase would end here
           and the whole enemy phase (and a win by turns) came before the rewind's free cursor */
        if (fe10_rewind_pending()) return;
#endif
        if (gameDataSettingsPtr(&lbl_803CAB38)->c2 != 0 ||
            (gameDataSettingsPtr(&lbl_803CAB38)->b18 != 1 && armyNextActionableUnit(0) == 0)) {
            ctrlInfoStripStartHideDelayed();
            nodeDestroy(p);
        }
    }
}
