#include "game/names.h"
#include "game/rC_8004BE18/decls.h"
#pragma use_lmw_stmw on

extern "C" void scrollToSavedCursor(void) {
    mapCursorSetTilePos(&lbl_803CAB38, lbl_803CA870.x11, lbl_803CA870.y12);
    moveLimitViewStop();
}

extern "C" void orderTargetSquarePickStart(MenuProc* b) {
    UnitCmdState* st = &lbl_803CA870;
    if (st->i18 == 3) {
        MenuProc* p = spriteCreateActive(lbl_8037D950, b);
        p->cursor = st->b0c == 0x33 ? gameDataArmyOrders(&lbl_803CAB38, 0) : gameDataArmyOrders(&lbl_803CAB38, 3);
    }
}
