#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" void mapLoadWithLinkedBlock(void) {
    mapLoadChapterData(&lbl_803CAB38, (u8*)&lbl_803CAB38 + 0x914);
}

extern "C" void mapStartModelsAndFocusHero(void) {
    Unit2* n;
    Unit2* u;
    hudPresetPlain(&lbl_803CAB38);
    unitsStartModelsActiveArmies();
    unitsRefreshMapPositionsActiveArmies();
#if TARGET_PC
    u = ((Unit2*)fe10_p32(*(u32*)(lbl_804CB814 + 4)));
#else
    u = *(Unit2**)(lbl_804CB814 + 4);
#endif
    while (u) {
        n = u->next4;
        if (skillTableHasName(u->x12c, lbl_804CA4D8)) {
            cursorMoveToUnit(u, 0);
            cameraSnapFocusAndEye();
            break;
        }
        u = n;
    }
}
