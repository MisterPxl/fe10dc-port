#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" void cursorToTargetEntryPositionAlt(void* p) {
    s8* w = (s8*)recordListCurrent(&lbl_803E7320);
    if (w == 0) {
        procScriptGotoState(p, 0x63);
    } else {
        mapCursorSetTilePos(&lbl_803CAB38, w[0], w[1]);
    }
}
