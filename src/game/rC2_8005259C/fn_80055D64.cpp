#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" void cursorMoveToCommandUnit(void) {
    Unit* u = lbl_803CA870.unit;
    mapCursorSetTilePos(&lbl_803CAB38, u->x102, u->y103);
}

extern "C" void roundHpStepNop(void) {
}

extern "C" void procWholeAtkSpawn(void* parent) {
    spriteCreateActive(lbl_8037DF90, parent);
}
